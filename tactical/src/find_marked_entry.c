#include "game.h"

/*
 * @000237b0: find the entry of entries with is_active set at the place
 * (x, y, level z). Its index goes to
 * marked_index (-1 when none) and the entry to cursor_entry. Returns the
 * 64-byte record of the entry's unit, or NULL when there is none.
 */
unsigned char *find_marked_entry(short x, short y, short z)
{
    struct entry14 *entry;
    short found = 0;
    unsigned char *result = NULL;
    short i;

    marked_index = -1;
    for (i = 0, entry = entries; i < 80; i++, entry++) {
        if (entry->is_active != 0 && entry->x == x
                && entry->y == y && entry->level == z) {
            marked_index = i;
            cursor_entry = entry;
            found = 1;
            break;
        }
    }
    if (found != 0) {
        result = loftemp_records + entry->source->loft_index * 64;
    }
    return result;
}
