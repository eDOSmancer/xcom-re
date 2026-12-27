#include "game.h"

#define LIST_SIZE 50
#define NO_SLOT 0xff      /* ends the list: -1, read as a byte */

/*
 * @000186e0: among the slots listed in flagged_slot_list find the one whose
 * item kind has the largest pickup_value for its distance: pickup_value
 * divided by the distance from the origin plus one. Returns its slot number,
 * or -1.
 */
short find_best_slot(void)
{
    short k;
    short divisor;
    short best_value;
    int value;
    short best;
    struct key_slot *slot;

    best = -1;
    k = best_value = 0;
    while ((unsigned char)flagged_slot_list[k] != NO_SLOT && k < LIST_SIZE) {
        slot = &key_slots[(unsigned char)flagged_slot_list[k]];
        divisor = setup_line_and_sum(current_x, current_y,
                                     slot->cell[1], slot->cell[0]);
        divisor++;
        value = item_kinds[slot->kind].pickup_value / divisor;
        if (value > best_value) {
            best_value = value;
            best = (unsigned char)flagged_slot_list[k];
        }
        k++;
    }
    return best;
}
