#include "game.h"

#define PLANE_FILL 0x10101010  /* four cells of colour 0x10 */
#define ENTRY_COUNT 80         /* entries of entries */

/*
 * @0002f3a0: write PLANE_FILL into the byte plane at source_map, once per
 * dword: level_cells * grid_levels / 4 + 1 of them. Then each entry of
 * entries that has is_active set and side clear is passed to
 * stamp_min_pattern with its two signed coordinates.
 */
void reset_plane_and_mark_entries(void)
{
    short count;
    short i;
    long *plane;
    struct entry14 *rec;

    rec = entries;
    plane = (long *)source_map;
    count = level_cells * grid_levels / 4 + 1; /* 4 bytes a dword */
    for (i = 0; i < count; i++) {
        *plane = PLANE_FILL;
        plane++;
    }
    for (i = 0; i < ENTRY_COUNT; i++) {
        if (rec->is_active != 0 && rec->side == 0) {
            stamp_min_pattern(source_map, rec->y, rec->x);
        }
        rec++;
    }
}
