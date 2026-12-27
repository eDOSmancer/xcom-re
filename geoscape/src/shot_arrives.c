#include "game.h"

#define LINK_COUNT 4
#define DOWN_PART 6 /* what this value of mission_part means is unknown */
#define SLOT_COUNT 50
#define TEXT_STEPS 50
#define SHOT_DOWN_FRAME 0x58 /* first of the frames, two for each size */

/*
 * The chance of a hit in percent, from half the accuracy of the weapon: that
 * half, and three times its part by the divisor on top. The sums stay in 16
 * bits, one step at a time. Expanded in place.
 */
static short hit_chance(short half, short divisor)
{
    short sum = half;

    sum /= divisor;
    sum *= 3;
    sum += half;
    return sum;
}


/*
 * @00031510: a shot of one weapon of a link arrives. When it hits, the unit
 * that the link follows takes damage; from half its capacity on it goes
 * down, from the full capacity on it is destroyed and every craft that was
 * on its way to it turns back.
 */
void shot_arrives(struct link_rec *link, short weapon)
{
    struct rec18 *weapon_rec;
    short hit;
    short chance;
    struct unit_rec *unit;
    short i;
    struct entry_1c *info;
    struct unit_rec *craft;
    short value;
    short slot;
    short sound;
    short frame;
    short half_accuracy;

    weapon_rec = link->p7e[weapon];
    half_accuracy = weapon_rec->accuracy / 2;
    unit = link->p86;
    info = link->p8a;
    frame = 0;
    sound = 0;
    slot = link->craft_slot;
    if (link->anim_frame != 0) {
        return;
    }
    chance = hit_chance(half_accuracy, 5 - link->field_0c);
    if (random_upto(100) < chance) {
        sound = 9;
        hit = weapon_rec->damage;
        hit += random_upto(hit);
        hit /= 2;
        link->text_id = 6;
        link->text_steps_left = TEXT_STEPS;
        link->countdown = 4;
        unit->damage += hit;
        value = info->field_02;
        if (unit->damage >= info->damage_capacity) {
            sound = 10;
            link->text_id = 7;
            link->text_steps_left = TEXT_STEPS;
            frame = SHOT_DOWN_FRAME + link->field_0c * 2;
            slots_flying--;
            if (unit->mission_part == DOWN_PART && unit->active == 2) {
                slots_on_mission--;
            }
            location[slot].kind = 0;
            unit->kind = -1;
            add_to_cell_totals(location[slot].longitude,
                               location[slot].latitude, value);
            for (i = 0; i < SLOT_COUNT; i++) {
                if (location[i].kind == 2) {
                    craft = &craftlist[location[i].unit];
                    if (craft->active == 1 && craft->slot == slot) {
                        craft->speed = unit_kind_table[craft->kind].max_speed;
                        location[i].is_detached = 1;
                        craft->slot = craft->base_slot;
                    }
                }
            }
        } else if (unit->damage > info->damage_capacity / 2) {
            sound = 10;
            link->text_id = 8;
            link->text_steps_left = TEXT_STEPS;
            frame = SHOT_DOWN_FRAME + link->field_0c * 2;
            slots_flying--;
            if (unit->mission_part == DOWN_PART && unit->active == 2) {
                slots_on_mission--;
            }
            add_to_cell_totals(location[slot].longitude,
                               location[slot].latitude, value / 2);
        }
        if (frame != 0) {
            for (i = 0; i < LINK_COUNT; i++) {
                if (link->craft_slot == interdata[i].craft_slot) {
                    interdata[i].countdown = 8;
                    interdata[i].anim_frame = frame;
                }
            }
        }
    }
    if (sound != 0) {
        play_sound(sound, 0x3f, 0xa0);
    }
}
