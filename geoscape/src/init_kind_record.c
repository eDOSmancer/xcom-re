#include "game.h"

/*
 * @000392f0: fill in an object slot from its place and a kind index on the
 * stack: it belongs to nobody, and the kind table supplies flag_08 when the
 * kind's flag byte is set. Kind 0x18 gets 10 in flag_08 and the two bytes
 * behind it. The caller removes the index from the stack (ret 4).
 */
void init_kind_record(struct key_slot *rec, short a, short b, short c,
    short kind)
{
    struct kind_info *info;

    rec->kind = (signed char)kind;
    rec->cell[0] = a;
    rec->cell[1] = b;
    rec->entry_index = -1;
    rec->field_05 = 0;
    info = &kind_table[kind];
    rec->key = -1;
    rec->cell[2] = c;
    if (info->is_ammo != 0)
        rec->flag_08 = info->rounds;
    else
        rec->flag_08 = 0;
    rec->field_09[0] = 0;
    rec->field_09[1] = 0;
    if (rec->kind == 0x18) {        /* kind 0x18: fixed values */
        rec->flag_08 = 10;
        rec->field_09[0] = 10;
        rec->field_09[1] = 10;
    }
    rec->is_flagged = 1;
    rec->is_marked = 0;
    rec->is_shown = 0;
    rec->bit_3 = 0;
}
