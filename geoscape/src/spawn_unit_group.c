#include <string.h>
#include "game.h"

/* The original copies the name inline; the library copy is the same code. */
#pragma intrinsic(strcpy)

/*
 * @00038ff0: add a group of 8 to 16 units to the tactical data. A roll
 * chooses one of two templates; each unit gets a record made from it, with
 * the name game_text[626], and a position entry of side 2. Nothing is added
 * once there are 80 positions.
 */
void spawn_unit_group(void)
{
    struct entry14 *pos;
    short k;
    short i;
    struct unit_template *tmpl;
    struct crew_row *crew;
    short limit;
    struct battle_unit *ref;

    crew = crew_table;
    pos = unipos_recs + unipos_count;
    ref = uniref_recs + uniref_count;
    if (random_upto(1) == 1) {
        tmpl = &unit_templates[25];
    } else {
        tmpl = &unit_templates[26];
    }
    limit = 8 + random_upto(8);
    for (k = 0; k < limit; k++) {
        if (unipos_count < 0x50) {
            ref->rank = tmpl->field_01;
            ref->bit_1 = tmpl->field_03;
            ref->bit_7 = 0;
            ref->unit_kind = tmpl->unit_kind;
            ref->facing = 0;
            ref->move_mode = tmpl->move_mode;
            ref->time_units = tmpl->time_units;
            ref->health = tmpl->health;
            ref->stun = 0;
            ref->energy = tmpl->energy;
            ref->reactions = tmpl->reactions;
            ref->load_limit = tmpl->load_limit;
            ref->armour_values[0] = tmpl->front_armour;
            ref->armour_values[1] = tmpl->left_armour;
            ref->armour_values[2] = tmpl->right_armour;
            ref->armour_values[3] = tmpl->rear_armour;
            ref->armour_values[4] = tmpl->under_armour;
            ref->base_accuracy = tmpl->base_accuracy;
            ref->turn_offset = tmpl->turn_offset;
            ref->max_time_units = ref->time_units;
            ref->max_health = ref->health;
            ref->max_energy = ref->energy;
            ref->unk_1c[0] = ref->reactions;
            ref->unk_1c[1] = tmpl->front_armour;
            ref->unk_1c[2] = tmpl->left_armour;
            ref->unk_1c[3] = tmpl->right_armour;
            ref->unk_1c[4] = tmpl->rear_armour;
            ref->unk_1c[5] = tmpl->under_armour;
            ref->unk_1c[6] = tmpl->field_11;
            ref->unk_1c[7] = tmpl->field_12;
            ref->unk_1c[8] = tmpl->field_13;
            ref->field_2e = tmpl->field_15;
            ref->height = 0;
            ref->unk_30 = tmpl->field_16;
            ref->stand_height = tmpl->stand_height;
            ref->kneel_height = tmpl->kneel_height;
            ref->base_height = tmpl->field_1a;
            ref->radius = tmpl->field_17;
            ref->left_hand = 0xff;
            ref->right_hand = 0xff;
            ref->armour_kind = tmpl->field_1b;
            ref->strike_accuracy = tmpl->field_0b;
            ref->psi_skill = tmpl->field_1c;
            ref->psi_strength = tmpl->field_1d;
            ref->morale = 100;
            ref->morale_loss_rate = tmpl->field_1e;
            ref->morale_state = 0;
            ref->walk_step = tmpl->field_1f;
            ref->walk_phase = 0;
            ref->unk_26[0] = tmpl->field_22;
            for (i = 0; i < 6; i++) {
                ref->wounds[i] = 0;
            }
            ref->unk_47[0] = tmpl->field_20;
            ref->unk_47[1] = 0;
            ref->memory_turns = tmpl->field_26;
            ref->plan = 0;
            ref->unk_2b = 1;
            if (mission_state.mission_mode < 2
                && random_upto(99) < crew->chance_percent) {
                ref->unk_2b = 1;
            }
            strcpy(ref->name, game_text[626]);
            ref->is_raised = 0;
            ref->has_turret = 0;
            ref->damage_turns = 0;
            ref->is_female = 0;
            ref->sprite_no = 0;
            ref->attack_index = 0xff;
            ref->shots_left = 0;
            ref->bit_0 = 0;
            ref->bit_2 = 0;
            ref->is_kneeling = 0;
            ref->bit_7 = 0;
            pos->x = 0;
            pos->y = -1;
            pos->level = 0;
            pos->side = 2;
            pos->is_active = 1;
            pos->bit_6 = 0;
            pos->in_group = tmpl->is_large;
            uniref_count++;
            ref++;
            unipos_count++;
            pos++;
        }
    }
}
