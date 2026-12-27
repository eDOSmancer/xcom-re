#include "game.h"

#define ENTRY_COUNT 80
#define NONE -1
#define HALF_VIEW 13  /* cells from the corner of the view to its middle */
#define NUMBER_PLACE 0xbc68  /* offset of the number on the screen */

/*
 * The levels between p and z. That it is a function of its own, used for
 * the first candidate only, is inferred.
 */
static short level_gap(struct entry14 *p, short z)
{
    return p->level < z ? z - p->level : p->level - z;
}


/*
 * @00029460: make the nearest unit of the active side that is neither
 * marked nor already offered (bit_3) the current one, and show it. A unit
 * is nearer when it is not further in height and closer or lower in height
 * distance. The distance counts from the current place, or from the middle
 * of the view when screen_mode is 0. When all units were offered, their
 * bit_3 is cleared and the search starts again; when there is none, nothing
 * changes. Works in some screen modes only.
 * searching is never cleared, but the original tests it. n is a distance
 * first and a loop counter later.
 */
void pick_nearest_unit(void)
{
    short best;
    short k;
    short best_len;
    struct entry14 *entry;
    short none_free;
    short z;
    short y;
    short searching;
    short x;
    short i;
    short gap;
    short n;
    struct entry14 *other;
    short best_gap;

    best = NONE;
    none_free = 1;
    searching = 1;
    if ((screen_mode == 0 || screen_mode == 1 || screen_mode == 3
         || screen_mode == 5 || screen_mode == 7)
            && reselecting == 0) {
        if (screen_mode != 0) {
            y = current_y;
            x = current_x;
            z = current_z;
        } else {
            y = view_y - HALF_VIEW;
            x = view_x - HALF_VIEW;
            z = view_z;
        }
        while (searching != 0 && best == NONE) {
            for (entry = entries, i = 0; i < ENTRY_COUNT; i++, entry++) {
                /* only the first entry of a large unit counts */
                while (entry->in_group && entry->part != 0) {
                    i++;
                    entry++;
                }
                if (i >= ENTRY_COUNT) {
                    break;
                }
                if (entry->is_active == 0 || entry->side != active_side
                        || i == current_index) {
                    continue;
                }
                if (entry->source->is_marked != 0) {
                    continue;
                }
                none_free = 0;
                if (entry->source->bit_3 != 0) {
                    continue;
                }
                if (best == NONE) {
                    best_gap = level_gap(entry, z);
                    best = i;
                    best_len = setup_line_and_sum(x, y, entry->x, entry->y);
                } else {
                    gap = entry->level < z ? z - entry->level
                                           : entry->level - z;
                    if (gap <= best_gap) {
                        n = setup_line_and_sum(x, y, entry->x, entry->y);
                        if (n < best_len || gap < best_gap) {
                            best = i;
                            best_len = n;
                            best_gap = gap;
                        }
                    }
                }
            }
            if (none_free == 0 && best == NONE) {
                for (other = entries, n = 0; n < ENTRY_COUNT; n++, other++) {
                    if (other->is_active != 0 && other->side == active_side
                            && n != current_index) {
                        other->source->bit_3 = 0;
                    }
                }
            }
            if (none_free != 0) {
                break;
            }
        }
        if (best != NONE) {
            for (entry = entries, k = 0; k < ENTRY_COUNT; k++, entry++) {
                entry->bit_7 = 0;
            }
            set_current_entry(best);
            current_unit->bit_3 = 1;
            screen_mode = 1;
            set_origin(current_y, current_x, current_z);
            refresh_unit_view();
            draw_view_window();
            load_mode_files(1);
            unpack_picture(icons_picture, screen);
            draw_small_number(layer_view_mode, 15, screen + NUMBER_PLACE);
            darken_mode_block();
        }
    }
}
