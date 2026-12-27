#include "game.h"

#define NAME_LENGTH 25
#define NAME_OFFSET 0x56

/*
 * @0001e510: set up the unit record of an entry of entries as a
 * Chryssalid (zombie == 0) or as a Zombie (zombie != 0). The name is
 * copied into the record; the 25 bytes of the name field are name[1..25].
 * The entry is marked as used and as a unit of the kind.
 */
void init_monster_entry(short index, short zombie)
{
    char name_chryssalid[NAME_LENGTH] = "Chryssalid";
    char name_zombie[NAME_LENGTH] = "Zombie";
    struct entry14 *entry;
    struct battle_unit *unit;
    short i;

    entry = &entries[index];
    entry->side = 1;
    entry->is_active = 1;
    unit = entry->source;
    unit->armour_worn = 0;
    unit->facing = 3;
    unit->move_mode = 0;
    unit->stun = 0;
    unit->base_accuracy = 0;
    unit->turn_offset = 0;
    unit->unk_22 = 0;
    unit->energy_regen = 0x14;
    unit->unk_24 = 0;
    unit->psi_skill = 0;
    unit->unk_26[0] = 0x39;
    unit->unk_26[1] = 0x12;
    unit->anim_frame = 0;
    unit->rank = 7;
    unit->field_2b = 0;
    unit->aggression = 2;
    unit->energy_shift = 1;
    unit->torso_part = 0;
    unit->loft_index = 3;
    unit->base_height = 0;
    unit->radius = 3;
    unit->left_hand = 0xff;
    unit->right_hand = 0xff;
    unit->strike_accuracy = 0x50;
    unit->morale = 100;
    unit->morale_state = 0;
    unit->walk_step = 4;
    unit->walk_phase = 0;
    for (i = 0; i < 6; i++) {
        unit->wounds[i] = 0;
    }
    unit->route_pos = 0;
    unit->route_index = 0;
    unit->unk_47[0] = 0;
    unit->plan = 0xff;
    unit->is_raised = 0;
    unit->move_done = 0;
    unit->has_turret = 0;
    unit->time_units = 0;
    unit->bit_0 = 0;
    unit->bit_1 = 0;
    unit->bit_2 = 0;
    unit->bit_5 = 0;
    unit->is_kneeling = 0;
    unit->bit_7 = 0;
    if (zombie == 0) {
        unit->unit_kind = 0xb;
        unit->health = 0x60;
        unit->energy = 0x8c;
        unit->reactions = 0x46;
        unit->load_limit = 0x6e;
        unit->front_armour = 0x22;
        unit->left_armour = 0x22;
        unit->right_armour = 0x22;
        unit->rear_armour = 0x22;
        unit->under_armour = 0x22;
        unit->max_time_units = 0x6e;
        unit->max_health = 0x60;
        unit->max_energy = 0x8c;
        unit->max_reactions = 0x46;
        unit->max_front_armour = 0x22;
        unit->max_left_armour = 0x22;
        unit->max_right_armour = 0x22;
        unit->max_rear_armour = 0x22;
        unit->max_under_armour = 0x22;
        unit->stand_height = 0x15;
        unit->kneel_height = 0x15;
        unit->psi_strength = 0x32;
        unit->morale_loss_rate = 1;
        unit->memory_turns = 4;
        unit->sprite_base = (int)unit_sprite_sets[11].pck;
        unit->sprite_table = unit_sprite_sets[11].tab;
        for (i = 0; i < NAME_LENGTH; i++) {
            unit->name[1 + i] = name_chryssalid[i];
        }
        unit->armour_kind = 9;
    } else {
        unit->unit_kind = 0x11;
        unit->health = 0x54;
        unit->energy = 0x8c;
        unit->reactions = 0x28;
        unit->load_limit = 0x54;
        unit->front_armour = 4;
        unit->left_armour = 4;
        unit->right_armour = 4;
        unit->rear_armour = 4;
        unit->under_armour = 4;
        unit->max_time_units = 0x28;
        unit->max_health = 0x54;
        unit->max_energy = 0x6e;
        unit->max_reactions = 0x28;
        unit->max_front_armour = 4;
        unit->max_left_armour = 4;
        unit->max_right_armour = 4;
        unit->max_rear_armour = 4;
        unit->max_under_armour = 4;
        unit->stand_height = 0x12;
        unit->kneel_height = 0x12;
        unit->psi_strength = 0x50;
        unit->morale_loss_rate = 0;
        unit->memory_turns = 3;
        unit->sprite_base = (int)unit_sprite_sets[17].pck;
        unit->sprite_table = unit_sprite_sets[17].tab;
        for (i = 0; i < NAME_LENGTH; i++) {
            unit->name[1 + i] = name_zombie[i];
        }
        unit->armour_kind = 0xd;
    }
}
