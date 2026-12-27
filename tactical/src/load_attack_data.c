#include "game.h"

/*
 * @00017c40: loads the data of the weapon (or item) of the unit of entry
 * `index` into the globals the attack code reads. A unit with a row number
 * in attack_index takes it from the tables of that row. Otherwise the key
 * slots are searched for one owned by this entry that holds an item kind; its
 * tables come from the kind of the slot, and the item kind to use is the
 * kind's own table_index when it has one, else the kind of the slot that is
 * tied to this one by its key.
 */
void load_attack_data(short index)
{
    struct battle_unit *unit;
    struct key_slot *slot;
    struct battle_item_kind *kind;
    short i;
    short j;
    short mode;

    loaded_ammo = NULL;
    attack_damage = 0;
    unit = entries[index].source;
    attack_kind_ptr = NULL;
    if (unit->attack_index != 0xff) {
        i = unit->attack_index;
        mode = unit_attacks[i].item;
        mark_set_index = shot_params[mode][0];
        shot_sound = shot_params[mode][1];
        if (unit->unit_kind == KIND_CELATID) {
            shot_sound = 0x30;
        }
        impact_sound = shot_params[mode][2];
        focus_box_size = shot_params[mode][3];
        attack_table_kind = unit_attacks[i].table_index;
        attack_damage = unit_attacks[i].damage;
        return;
    }
    slot = key_slots;
    for (i = 0; i < 170; i++, slot++) {
        if (slot->kind != -1 && slot->entry_index == index
                && (slot->hand == 0 || slot->hand == 1)
                && slot->key == -1) {
            kind = item_kinds + slot->kind;
            if (kind->is_weapon != 0) {
                attack_kind_ptr = &slot->kind;
                if (kind->table_index != -1) {
                    mark_set_index = shot_params[slot->kind][0];
                    shot_sound = shot_params[slot->kind][1];
                    impact_sound = shot_params[slot->kind][2];
                    focus_box_size = shot_params[slot->kind][3];
                    attack_table_kind = kind->table_index;
                    attack_damage = kind->damage;
                    return;
                }
                loaded_ammo = key_slots;
                for (j = 0; j < 170; j++, loaded_ammo++) {
                    if (loaded_ammo->kind != -1 && loaded_ammo->key == i
                            && loaded_ammo->rounds_or_fuse != 0) {
                        attack_damage =
                            item_kinds[loaded_ammo->kind].damage;
                        attack_table_kind =
                            item_kinds[loaded_ammo->kind].table_index;
                        mark_set_index = shot_params[slot->kind][0];
                        shot_sound = shot_params[slot->kind][1];
                        impact_sound = shot_params[slot->kind][2];
                        focus_box_size = shot_params[slot->kind][3];
                        return;
                    }
                }
            }
        }
    }
}
