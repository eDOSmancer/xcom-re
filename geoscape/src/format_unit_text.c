#include <string.h>

#include "game.h"

#pragma intrinsic(strcpy, strcat) /* the original expands both inline (-oi) */

#define SCALE 100 /* multiplier before each division of a unit value */

/*
 * @0003f700: builds the text line of record `index` in unit_text and
 * fills the unit values fuel_scaled..DAT_0006a8c0 from the unit that the
 * record selects. The label is copied from game_text, then a dash and
 * the value from format_decimal are appended.
 */
void format_unit_text(short index)
{
    struct entry_1c *entry;

    cur_craft = &craftlist[location[index].unit];
    entry = &unit_kind_table[cur_craft->kind];
    cur_craft_type = entry;
    fuel_scaled = (unsigned int)(cur_craft->fuel * SCALE)
                   / (unsigned int)entry->fuel_capacity;
    damage_scaled = (unsigned int)(cur_craft->damage * SCALE)
                   / (unsigned int)entry->damage_capacity;
    weapon1_id = cur_craft->weapon_1;
    weapon1_rounds = cur_craft->rounds_1;
    weapon2_id = cur_craft->weapon_2;
    weapon2_rounds = cur_craft->rounds_2;
    DAT_0006a8ba = cur_craft->field_08;
    strcpy(unit_text, game_text[entry->text_index]);
    strcat(unit_text, label_separator);
    strcat(unit_text, format_decimal(location[index].value));
}
