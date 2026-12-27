#include "game.h"

/*
 * @000318c0: one turn of a link (a 142-byte record of interdata). With a
 * chance of 60 percent a shot is rolled: the damage record takes the hit,
 * and when the damage passes its limit the damage is cut back, the slot
 * is cleared and the cell totals of the slot it hits are updated. Then the
 * sound of the shot is played when a shot was made.
 */
void unit_turn(struct link_rec *link)
{
    struct entry_1c *pc;
    struct entry_1c *pa;
    struct unit_rec *pb;
    short sound = 0;
    short hit;

    link->text_id = 10;
    pa = link->p8a;
    pb = link->p76;
    pc = link->p7a;
    link->text_steps_left = 50;
    if (random_upto(100) > 40) {
        sound = 11;
        hit = random_upto(pa->weapon_power);
        if (hit != 0) {
            pb->damage += hit;
            link->text_id = sound;
            if (pb->damage > pc->damage_capacity / 2 && link->field_1a <= 2) {
                link->field_1a = 0;
            }
            if (pb->damage > pc->damage_capacity) {
                slots_flying--;
                slots_at_work--;
                pb->damage = pc->damage_capacity;
                sound = 12;
                link->field_1a = 0;
                link->field_6e = 0x50;
                link->text_id = sound;
                location[link->target_slot].kind = 0;
                pb->kind = 0xff;
                add_to_cell_totals(location[link->craft_slot].longitude,
                                   location[link->craft_slot].latitude,
                                   pc->field_02);
            }
        }
    }
    if (sound != 0) {
        play_sound(sound, 0x3f, 0xa0);
    }
}
