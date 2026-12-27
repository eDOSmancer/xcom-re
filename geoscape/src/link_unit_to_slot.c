#include "game.h"

#define LINK_COUNT 4         /* records behind interdata */

/*
 * @0002fea0: let the unit unit_id begin to follow the slot `slot`, in the
 * first link record whose flag is 1, if it is faster than the unit there.
 * The record gets its start values, the two weapons of the pursuer and the
 * records of both units. The unit followed gets a new speed_countdown, at
 * random, unless another link is on the same slot already.
 */
void link_unit_to_slot(short unit_id, short arg2, short slot)
{
    struct entry_1c *kind;
    struct link_rec *link;
    short found;
    short index;
    short row;
    short col;
    struct unit_rec *unit;

    unit = &craftlist[location[slot].unit];
    kind = &unit_kind_table[unit->kind];
    link = interdata;
    for (index = 0; index < LINK_COUNT; index++, link++) {
        if (link->flag == 1) {
            format_unit_text(unit_id);
            if (cur_craft->speed > unit->speed
                && cur_craft->altitude != 0) {
                time_scale = 1;
                time_steps_left = 1;
                if (link_sound_on == 0) {
                    play_sound(0x82, 0x3f, 0xa0);
                    link_sound_on = 1;
                }
                link->flag = 0;
                link->craft_kind = cur_craft->kind;
                link->field_04 = location[unit_id].value;
                link->craft_slot = slot;
                link->target_slot = unit_id;
                link->field_08 = arg2;
                link->is_expanded = 1;
                link->field_10 = 0;
                link->text_id = 1;
                link->text_steps_left = 50;
                link->field_1a = 0;
                link->distance = 0x280;
                link->field_1e = 0x230;
                link->field_20 = 0;
                link->craft_speed = cur_craft->speed;
                link->weapon_kind[0] = weapon1_id;
                link->weapon_kind[1] = weapon2_id;
                link->reload_wait[0] = 0;
                link->reload_wait[1] = 0;
                link->countdown = 0;
                link->anim_frame = 0;
                link->field_6c = 0;
                link->field_6e = 0;
                link->field_70 = 0;
                link->p7a = cur_craft_type;
                link->p7e[0] = &store_items[weapon1_id];
                link->p7e[1] = &store_items[weapon2_id];
                link->p76 = cur_craft;
                link->field_72 = cur_craft->kind;
                link->field_74 = unit->kind;
                link->p86 = unit;
                link->p8a = kind;
                link->field_0c = 5 - kind->field_0e;
                found = 0;
                for (row = 0; row < LINK_COUNT; row++) {
                    if (row != index && interdata[row].flag == 0
                        && interdata[row].craft_slot == slot) {
                        found = 1;
                    }
                }
                if (found == 0) {
                    unit->reload_countdown = 0;
                    unit->speed_countdown = kind->field_12 - difficulty * 30
                        + random_upto(kind->field_12);
                }
                for (row = 0; row < 2; row++) {
                    for (col = 0; col < 15; col++) {
                        link->field_24[row][col] = 0;
                    }
                }
                cur_craft->link = index;
                if (cur_craft_type->max_speed >= unit->speed) {
                    cur_craft->speed = unit->speed;
                }
                link_count++;
                draw_strips_to_screen(unit_id);
            }
            return;
        }
    }
}
