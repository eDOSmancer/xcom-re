#include <string.h>
#include "game.h"

/* The original copies the names inline; the library copy is the same code. */
#pragma intrinsic(strcpy, strcat)

#define CREW_ROWS 55           /* rows of crew_table */
#define PLACED_ROWS 17         /* rows of craft_objects */
#define UNIT_TOTAL 80          /* records of unipos_recs and uniref_recs */
#define OBPOS_TOTAL 170        /* records of obposref_recs */
#define NAMED_RANKS 7          /* ranks whose name follows the race */
#define LAST_MONTH 9           /* last row of item_set_by_roll */
#define CARRIED 5              /* items in one set */
#define ITEM_18 0x18           /* starts with 10 in three fields */
#define ITEM_2D 0x2d           /* two of them on each cell of value 3 */
#define CELL_3 3

/*
 * @000384b0: add the units of side 1 for a battle at a craft or place of
 * the given kind to the tactical data: a record, a position (four for a
 * large unit) and the things each unit carries. Their number depends on
 * the difficulty, their equipment on months_elapsed (at most 9) and a roll,
 * their values on the difficulty. Then come objects that lie in the
 * craft (mission mode 0) or on the cells of value 3 (mode 3).
 * The first test for room looks at the record unit_templates[rank], not at
 * the one of the unit itself; the original does the same.
 * `count` is not set for a difficulty above 4, which the menu does not
 * offer: it then keeps the number of the row before.
 * After the last call in mode 3 neither slot nor count advances; the
 * original does the same.
 */
void build_units_of_kind(short kind, short group)
{
    unsigned char item;
    short roll;
    short width;
    struct unit_template *tmpl;
    struct key_slot *slot;
    short count;
    short divisor;
    short template_no;
    short y;
    short i;
    struct crew_row *crew;
    short set;
    short month;
    short j;
    short k;
    short x;
    short level;
    struct battle_unit *ref;
    struct placed_item_row *placed;
    struct entry14 *pos;
    int total;

    crew = crew_table;
    pos = unipos_recs + unipos_count;
    placed = craft_objects;
    ref = uniref_recs + uniref_count;
    slot = obposref_recs;
    divisor = 1;
    if (difficulty == 0) {
        divisor = 2;
    }
    obposref_count = 0;
    for (k = 0; k < CREW_ROWS; crew++, k++) {
        if (crew->kind == kind) {
            if (difficulty < 2) {
                count = crew->low_count;
            } else if (difficulty < 4) {
                total = crew->low_count + crew->high_count;
                count = total / 2;
            } else if (difficulty == 4) {
                count = crew->high_count;
            }
            if (crew->extra_count != 0) {
                count += random_upto(crew->extra_count);
            }
            if (count != 0) {
                for (i = 0; i < count; i++) {
                    tmpl = &unit_templates[crew->rank];
                    if ((tmpl->is_large == 0 && unipos_count < UNIT_TOTAL)
                        || (tmpl->is_large != 0
                            && unipos_count + 4 < UNIT_TOTAL)) {
                        month = months_elapsed;
                        if (month > LAST_MONTH) {
                            month = LAST_MONTH;
                        }
                        roll = random_upto(9);
                        set = item_set_by_roll[month][roll];
                        template_no = rank_template[group][crew->rank - 1];
                        tmpl = &unit_templates[template_no];
                        ref->rank = tmpl->field_01;
                        ref->bit_1 = tmpl->field_03;
                        ref->bit_7 = 0;
                        ref->unit_kind = tmpl->unit_kind;
                        ref->armour_worn = 0;
                        ref->facing = 0;
                        ref->move_mode = tmpl->move_mode;
                        ref->time_units = tmpl->time_units
                            + difficulty * 4 * tmpl->time_units / 100;
                        ref->health = tmpl->health;
                        ref->stun = 0;
                        ref->energy = tmpl->energy
                            + difficulty * 4 * tmpl->energy / 100;
                        ref->reactions = tmpl->reactions
                            + difficulty * 6 * tmpl->reactions / 100;
                        ref->load_limit = tmpl->load_limit
                            + difficulty * 2 * tmpl->load_limit / 100;
                        ref->armour_values[0] = tmpl->front_armour / divisor;
                        ref->armour_values[1] = tmpl->left_armour / divisor;
                        ref->armour_values[2] = tmpl->right_armour / divisor;
                        ref->armour_values[3] = tmpl->rear_armour / divisor;
                        ref->armour_values[4] = tmpl->under_armour / divisor;
                        ref->base_accuracy = tmpl->base_accuracy
                            + difficulty * 6 * tmpl->base_accuracy / 100;
                        ref->base_accuracy /= divisor;
                        ref->turn_offset = tmpl->turn_offset;
                        ref->max_time_units = ref->time_units;
                        ref->max_health = ref->health;
                        ref->max_energy = ref->energy;
                        ref->unk_1c[0] = ref->reactions;
                        ref->unk_1c[1] = tmpl->front_armour / divisor;
                        ref->unk_1c[2] = tmpl->left_armour / divisor;
                        ref->unk_1c[3] = tmpl->right_armour / divisor;
                        ref->unk_1c[4] = tmpl->rear_armour / divisor;
                        ref->unk_1c[5] = tmpl->under_armour / divisor;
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
                        ref->strike_accuracy = tmpl->field_0b
                            + difficulty * 4 * tmpl->field_0b / 100;
                        ref->psi_skill = tmpl->field_1c
                            + difficulty * 4 * tmpl->field_1c / 100;
                        ref->psi_strength = tmpl->field_1d
                            + difficulty * 4 * tmpl->field_1d / 100;
                        ref->morale = 100;
                        ref->morale_loss_rate = tmpl->field_1e;
                        ref->morale_state = 0;
                        ref->walk_step = tmpl->field_1f;
                        ref->walk_phase = 0;
                        ref->anim_frame = 0;
                        ref->unk_26[0] = tmpl->field_22;
                        for (j = 0; j < 6; j++) {
                            ref->wounds[j] = 0;
                        }
                        ref->unk_47[0] = tmpl->field_20;
                        ref->unk_47[1] = 0;
                        ref->unk_26[1] = tmpl->unk_24[0];
                        ref->memory_turns = tmpl->field_26;
                        ref->plan = 0;
                        ref->aggression = tmpl->unk_24[1];
                        ref->anim_frame = 0;
                        ref->unk_2b = 0;
                        if ((mission_state.mission_mode == 0
                             || mission_state.mission_mode == 4)
                            && random_upto(99) < crew->chance_percent) {
                            ref->unk_2b = 1;
                        }
                        strcpy(ref->name,
                            game_text[kind_pair_text[ref->unit_kind - 4]]);
                        if (crew->rank < NAMED_RANKS) {
                            strcat(ref->name, space_text);
                            strcat(ref->name,
                                game_text[rank_text[ref->rank - 1]]);
                        }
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
                        if (ref->unit_kind == 9) {
                            ref->attack_index = 5;
                            ref->shots_left = 0xff;
                        }
                        if (ref->unit_kind == 14) {
                            ref->attack_index = 6;
                            ref->shots_left = 0xff;
                        }
                        if (ref->unit_kind == 13) {
                            ref->attack_index = 7;
                            ref->shots_left = 0xff;
                        }
                        pos->y = -1;
                        pos->x = 0;
                        pos->level = 0;
                        pos->side = 1;
                        pos->is_active = 1;
                        pos->bit_6 = 0;
                        pos->in_group = tmpl->is_large;
                        if (tmpl->is_large != 0) {
                            pos->part = 0;
                            for (j = 1; j < 4; j++) {
                                pos++;
                                pos->y = 0;
                                pos->x = 0;
                                pos->level = 0;
                                pos->side = 1;
                                pos->is_active = 1;
                                pos->in_group = 1;
                                pos->bit_6 = 0;
                                pos->part = j;
                                unipos_count++;
                            }
                        }
                        for (j = 0; j < CARRIED; j++) {
                            if (crew->items[set][j] != 0) {
                                while (slot->kind != -1
                                       && obposref_count < OBPOS_TOTAL) {
                                    slot++;
                                    obposref_count++;
                                }
                                if (obposref_count < OBPOS_TOTAL) {
                                    item = crew->items[set][j];
                                    slot->kind = item;
                                    slot->cell[0] = 0;
                                    slot->cell[1] = 0;
                                    slot->cell[2] = 0;
                                    slot->entry_index = unipos_count;
                                    slot->field_05 = 2;
                                    slot->key = -1;
                                    if (kind_table[item].is_ammo != 0) {
                                        slot->flag_08 =
                                            kind_table[item].rounds;
                                    } else {
                                        slot->flag_08 = 0;
                                    }
                                    slot->field_09[0] = 0;
                                    slot->field_09[1] = 0;
                                    if (slot->kind == ITEM_18) {
                                        slot->flag_08 = 10;
                                        slot->field_09[0] = 10;
                                        slot->field_09[1] = 10;
                                    }
                                    slot->is_flagged = 1;
                                    slot->is_marked = 0;
                                    slot->is_shown = 0;
                                    slot->bit_3 = 0;
                                    slot++;
                                    obposref_count++;
                                }
                            }
                        }
                        uniref_count++;
                        pos++;
                        unipos_count++;
                        ref++;
                    }
                }
            }
        }
    }
    if (mission_state.mission_mode == 0) {
        for (k = 0; k < PLACED_ROWS; k++, placed++) {
            if (placed->kind == kind
                && random_upto(99) < placed->chance) {
                while (slot->kind != -1 && obposref_count < OBPOS_TOTAL) {
                    slot++;
                    obposref_count++;
                }
                if (obposref_count < OBPOS_TOTAL) {
                    /* placed[1]: corner of the craft on the map */
                    x = geodata_block[0].placed[1].x10 + placed->x;
                    y = geodata_block[0].placed[1].y10 + placed->y;
                    level = geodata_block[0].levels
                        - object_shapes[kind].height_levels + placed->level;
                    init_kind_record(slot, x, y, level, placed->item);
                    slot++;
                    obposref_count++;
                }
            }
        }
    }
    if (mission_state.mission_mode == 3) {
        width = geodata_block[0].width;
        for (i = 0; i < width; i++) {
            for (k = 0; k < width; k++) {
                if (geodata_block[0].cell[i * width + k] == CELL_3) {
                    while (slot->kind != -1 && obposref_count < OBPOS_TOTAL) {
                        slot++;
                        obposref_count++;
                    }
                    if (obposref_count < OBPOS_TOTAL) {
                        init_kind_record(slot, i * 10 + 14, k * 10 + 2, 0,
                            ITEM_2D);
                        slot++;
                        obposref_count++;
                        if (obposref_count < OBPOS_TOTAL) {
                            init_kind_record(slot, i * 10 + 16, k * 10 + 2, 0,
                                ITEM_2D);
                        }
                    }
                }
            }
        }
    }
}
