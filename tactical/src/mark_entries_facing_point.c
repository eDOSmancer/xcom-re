#include "game.h"

#define ENTRY_COUNT 80
#define FACINGS 8
#define SHORT_LINE 4

/*
 * @00022a80: apply damage to the active entries whose grid cell is not
 * empty: the byte of the cell goes into attack_damage, the entry and its
 * index into cursor_entry and marked_index. The code for apply_damage is 4
 * when the point (x, y, z) is near and not above the entry; otherwise it
 * follows from the direction of the point relative to the unit's facing,
 * by quarters: 0, 2, 3, 1.
 */
void mark_entries_facing_point(short mode, short x, short y, short z)
{
    struct entry14 *entry;
    short facing;
    short i;
    short dist;
    short direction;
    unsigned char *cell;
    short quarter;
    short d;
    short code;

    code = 0;
    entry = entries;
    for (i = 0; i < ENTRY_COUNT; i++, entry++) {
        if (entry->is_active) {
            cell = grid_cell_address(entry->x, entry->y, entry->level);
            if (*cell != 0) {
                attack_damage = *cell;
                cursor_entry = entry;
                marked_index = i;
                if (mode != 0) {
                    attack_table_kind = 5;    /* 5 or 2, by mode */
                } else {
                    attack_table_kind = 2;
                }
                dist = setup_line_and_sum(x, y, entry->x, entry->y);
                if (dist < SHORT_LINE && entry->level >= z) {
                    code = 4;
                } else {
                    direction = offset_direction(y, x, entry->y, entry->x);
                    d = direction + FACINGS / 2;
                    if (d >= FACINGS) {
                        d -= FACINGS;
                    }
                    facing = entry->source->facing;
                    d -= facing;
                    if (d < 0) {
                        d += FACINGS;
                    }
                    quarter = d / 2;
                    if (quarter == 0) {
                        code = 0;
                    }
                    if (quarter == 1) {
                        code = 2;
                    }
                    if (quarter == 2) {
                        code = 3;
                    }
                    if (quarter == 3) {
                        code = 1;
                    }
                }
                apply_damage(code, 0);
            }
        }
    }
}
