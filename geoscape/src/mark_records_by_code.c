#include "game.h"

/*
 * @0002f200: clear the 16 flags at item_known. Then, for each of the 96
 * records of research_table of kind 3 with an id from 0x22 to 0x31 and bit 0
 * of flags_0a set, set item_known at the id less 0x22.
 */
void mark_records_by_code(void)
{
    short slot;
    short i;
    struct table22 *rec;

    rec = research_table;
    for (slot = 0; slot < 16; slot++) {
        mission_state.item_known[slot] = 0;
    }
    for (i = 0; i < 96; i++) {
        if (rec->kind_06 == 3) {
            if (rec->id_07 > 0x21 && rec->id_07 < 0x32
                && (rec->flags_0a & 1) != 0) {
                mission_state.item_known[rec->id_07 - 0x22] = 1;
            }
        }
        rec++;
    }
}
