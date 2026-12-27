#include "game.h"

/*
 * @00039360: clears three scan tables, then sets item_known for each
 * record of research_table with kind 3, an id from 0x22 to 0x31 and bit 0
 * of its flags set. Takes no arguments and returns nothing.
 */
void init_tables(void)
{
    struct table22 *rec = research_table;
    short i;

    for (i = 0; i < 10; i++) {
        mission_state.mission_data[i] = 0;
    }
    for (i = 0; i < 13; i++) {
        mission_state.mission_score[i].count = 0;
        mission_state.mission_score[i].points = 0;
    }
    for (i = 0; i < 16; i++) {
        mission_state.item_known[i] = 0;
    }
    for (i = 0; i < 96; i++) {
        if (rec->kind_06 == 3 && rec->id_07 > 0x21 && rec->id_07 < 0x32
            && (rec->flags_0a & 1) != 0) {
            mission_state.item_known[rec->id_07 - 0x22] = 1;
        }
        rec++;
    }
}
