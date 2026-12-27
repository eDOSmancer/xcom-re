#include "game.h"

/* clear the location slot `slot` of a craft and the craft record behind it
   (expanded in place) */
static void free_craft(short slot)
{
    short u;

    u = location[slot].unit;
    location[slot].kind = 0;
    craftlist[u].kind = 0;
}


/*
 * @00017aa0: removes base `base`. Its slot and unit go, and every soldier,
 * transfer, production line, store and map entry that belongs to it is
 * cleared. The base's own record is marked as empty. When no base is left
 * show_screen_set(2) is called; otherwise the base index of the current
 * selection follows the first free base.
 */
void remove_base(short base)
{
    short j = 0;
    short region;
    short unit;
    struct project_rec *pp;
    short u;
    struct slot_entry *entry = NULL;
    short found = 0;
    short i;

    entry = &location[base];
    unit = entry->unit;
    entry->kind = 0;
    baselist[unit].name[0] = 0;
    baselist[unit].unused = 1;
    region = find_region(entry->longitude, entry->latitude);
    if (region >= 0 && region < 12) {
        xbase_marks[region].found = 0;
        xbase_marks[region].slot = 0;
    }

    for (i = 0; i < 50; i++) {
        if (location[i].kind == 2) {
            u = location[i].unit;
            if (base == craftlist[u].base_slot) {
                location[i].kind = 0;
                craftlist[u].kind = -1;
            }
        }
    }

    for (j = 0; j < 250; j++) {
        if (soldierlist[j].rank != -1 && soldierlist[j].base == base) {
            soldierlist[j].rank = -1;
        }
    }

    for (j = 0; j < 96; j++) {
        pp = &baseprojects[unit];
        pp->entry[j] = 0;
        pp->scientists[j] = 0;
    }

    for (i = 0; i < 35; i++) {
        baseproduct[unit].hours_left[i] = 0;
        baseproduct[unit].engineers[i] = 0;
        baseproduct[unit].ordered[i] = 0;
        baseproduct[unit].made[i] = 0;
    }

    for (i = 0; i < 100; i++) {
        if (transfer[i].quantity != 0 && transfer[i].to_base == base) {
            if (transfer[i].kind == 1) {
                free_craft(transfer[i].item);
            }
            if (transfer[i].kind == 2) {
                soldierlist[transfer[i].item].rank = -1;
            }
            if (transfer[i].kind == 1) {
                alienstore[transfer[i].item].first = 0;
            }
            transfer[i].quantity = 0;
        }
    }

    for (i = 0; i < 50; i++) {
        if (alienstore[i].first != 0 && alienstore[i].base == base) {
            alienstore[i].first = 0;
        }
    }

    found = 0;
    for (i = 0; i < 8; i++) {
        if (baselist[i].unused == 0) {
            found = 1;
            break;
        }
    }
    if (found == 0) {
        show_screen_set(2);
        main_loop_done = 1;
        start_mode = 0;
    } else if (screen_pick == unit) {
        screen_pick = i;
    }
}
