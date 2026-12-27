#include <string.h>
#include "game.h"

/* The original copies the names inline; the library copy is the same code. */
#pragma intrinsic(strcpy)

#define UNIT_TOTAL 80           /* records of uniref_recs */
#define SLOT_TOTAL 50           /* records of location */
#define SOLDIER_TOTAL 250       /* records of soldierlist */
#define KIND_CRAFT 2            /* slot_entry.kind of a craft */
#define TANK_KINDS 5
#define FIRST_TANK 10           /* item number of tank 0 */
#define FIRST_LOAD 15           /* item number of the first other item */
#define LOAD_KINDS 47
#define FIRST_TANK_VALUES 24    /* records of unit_templates for the tanks */
#define HOVER_TANK_VALUES 32
#define CREW_LIMIT 40
#define UNSHOWN_ITEM 45         /* other item that never gets an object */
#define ITEM_WITH_THREE 24      /* its three load counts all start at 10 */
#define OBJECT_LIMIT 110
#define GRID 6                  /* a base has 6 by 6 cells */
#define CELL_SIZE 10
#define STORES_MODULE 7         /* module number of the general stores */
#define STORES_CELL 4           /* cell of the same in the battle grid */
#define TANK_NAMES 526          /* names of the tanks in game_text */
#define MODE_BASE 2             /* mission mode: a base of the player */
#define MODE_GRID 3             /* mission mode: a random grid */
#define MODE_SINGLE 4           /* mission mode: battle at a single slot */

/*
 * @00037770: list the units and the objects for a battle at `slot`. They
 * come from the craft in that slot, or from the base (with the load of its
 * craft) when the base is attacked. The load goes down on random points of
 * the general stores, the crew and load of a craft on the places of its map.
 */
void rebuild_slot_lists(short slot)
{
    short last;
    short n;
    short i;
    short x;
    struct unit_rec *craft;
    short load_count;
    short a;
    short b;
    short ok;
    short kind;
    short count;
    struct unit_rec *u;
    struct battle_unit *ref;
    struct key_slot *obj;
    short total;
    struct unit_template *tmpl;
    short w;
    struct entry14 *pos;
    struct soldier_rec *soldier;
    short level;
    short y;
    struct cell_point pts[5];   /* corners of the stores */
    struct base_rec *base;
    short j;
    short k;

    soldier = soldierlist;
    craft = craftlist + location[slot].unit;
    obj = obposref_recs;
    pos = unipos_recs;
    ref = uniref_recs;
    total = 0;
    kind = geodata_block[0].placed[0].id;
    unipos_count = 0;
    uniref_count = 0;
    obposref_count = 0;
    place_index = 0;
    for (i = 0; i < UNIT_TOTAL; i++) {
        uniref_recs[i].soldier_index = 0xff;
    }
    if (mission_state.mission_mode == MODE_BASE) {
        base = &baselist[location[slot].unit];
        for (i = 0; i < SLOT_TOTAL; i++) {
            if (location[i].kind == KIND_CRAFT) {
                u = &craftlist[location[i].unit];
                if (u->base_slot == slot && u->work_state != 1
                    && u->work_state != -1) {
                    for (j = 0; j < 55; j++) {
                        base->stores[FIRST_TANK + j] += u->carried_items[j];
                    }
                }
            }
        }
    }

    for (i = 0; i < TANK_KINDS; i++) {
        if (mission_state.mission_mode == MODE_BASE) {
            count = base->stores[FIRST_TANK + i];
            base->stores[FIRST_TANK + i] = 0;
        } else {
            count = craft->carried_items[i];
        }
        if (count != 0) {
            for (j = 0; j < count; j++) {
                if (total < CREW_LIMIT) {
                    total += 4;
                    if (i < 3) {
                        tmpl = &unit_templates[FIRST_TANK_VALUES];
                    } else {
                        tmpl = &unit_templates[HOVER_TANK_VALUES];
                    }
                    ref->turn_offset = 0;
                    if (i < 3) {
                        ref->rank = 0;
                    } else {
                        ref->rank = 1;
                    }
                    ref->field_2e = i;
                    ref->bit_1 = tmpl->field_03;
                    if (i == 3 || i == 4) {
                        ref->bit_1 = 1;
                    }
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
                    ref->energy_shift = 1;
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
                    for (w = 0; w < 6; w++) {
                        ref->wounds[w] = 0;
                    }
                    ref->unk_26[1] = soldier->value;
                    ref->unk_47[0] = tmpl->field_20;
                    ref->unk_47[1] = 0;
                    ref->unk_2b = 0;
                    strcpy(ref->name, game_text[TANK_NAMES + i]);
                    ref->is_raised = 0;
                    ref->has_turret = 1;
                    ref->anim_frame = 0;
                    ref->damage_turns = 0;
                    ref->is_female = 0;
                    ref->sprite_no = 0;
                    ref->bit_0 = 0;
                    ref->bit_2 = 0;
                    ref->is_kneeling = 0;
                    ref->bit_7 = 0;
                    ref->attack_index = i;
                    if (i == 2 || i == 3) {
                        ref->shots_left = 0xff;
                    } else if (i == 0) {
                        ref->shots_left = 30;
                    } else {
                        ref->shots_left = 8;
                    }
                    for (k = 0; k < 4; k++) {
                        if (mission_state.mission_mode > 1
                            && mission_state.mission_mode != MODE_SINGLE) {
                            pos->y = -1;
                        } else {
                            pos->y = crew_places[kind][place_index].y
                                + geodata_block[0].placed[0].x10;
                            pos->x = crew_places[kind][place_index].x
                                + geodata_block[0].placed[0].y10;
                            pos->level = crew_places[kind][place_index].level
                                + geodata_block[0].levels - 3;
                        }
                        pos->side = 0;
                        pos->turns_counted = 0xff;
                        pos->is_active = 1;
                        pos->in_group = 1;
                        pos->bit_6 = 0;
                        pos->part = k;
                        place_index++;
                        unipos_count++;
                        pos++;
                    }
                    uniref_count++;
                    ref++;
                }
            }
        }
    }

    for (i = 0; i < SOLDIER_TOTAL; soldier++, i++) {
        if (soldier->rank != -1) {
            ok = 0;
            if (mission_state.mission_mode == MODE_BASE) {
                if (soldier->base == slot && soldier->recovery_days == 0) {
                    if (soldier->craft == -1) {
                        ok = 1;
                    } else {
                        j = location[soldier->craft].unit;
                        if (craftlist[j].is_at_base != 0) {
                            ok = 1;
                        }
                    }
                }
                if (total > CREW_LIMIT - 1) {
                    ok = 0;
                }
            } else if (soldier->craft == slot) {
                ok = 1;
            }
            if (ok != 0) {
                total++;
                ref->armour_kind = 1;
                if (soldier->armour == 1) {
                    ref->armour_kind = 2;
                }
                if (soldier->armour >= 1) {
                    ref->armour_kind = 3;
                }
                ref->bit_1 = 0;
                ref->bit_7 = 0;
                if (soldier->armour > 1) {
                    ref->bit_7 = 1;
                }
                ref->unit_kind = soldier->armour;
                ref->armour_worn = soldier->armour;
                if (soldier->armour == 3) {
                    ref->unit_kind = 2;
                    ref->bit_1 = 1;
                }
                ref->unk_26[0] = soldier->armour + 31;
                if (soldier->armour == 3) {
                    ref->unk_26[0] = 33;
                }
                ref->facing = 0;
                ref->move_mode = 0;
                ref->time_units = soldier->initial[0] + soldier->gained[0];
                ref->health = soldier->initial[1] + soldier->gained[1];
                ref->stun = 0;
                ref->energy = soldier->initial[2] + soldier->gained[2];
                ref->reactions = soldier->initial[3] + soldier->gained[3];
                ref->load_limit = soldier->initial[4] + soldier->gained[4];
                ref->armour_values[0] = armour_sides[soldier->armour][0];
                ref->armour_values[1] = armour_sides[soldier->armour][1];
                ref->armour_values[2] = armour_sides[soldier->armour][2];
                ref->armour_values[3] = armour_sides[soldier->armour][3];
                ref->armour_values[4] = armour_sides[soldier->armour][4];
                ref->base_accuracy = soldier->initial[5] + soldier->gained[5];
                ref->turn_offset = soldier->initial[6] + soldier->gained[6];
                ref->max_time_units = ref->time_units;
                ref->max_health = ref->health;
                ref->max_energy = ref->energy;
                ref->unk_1c[0] = ref->reactions;
                ref->unk_1c[1] = ref->armour_values[0];
                ref->unk_1c[2] = ref->armour_values[1];
                ref->unk_1c[3] = ref->armour_values[2];
                ref->unk_1c[4] = ref->armour_values[3];
                ref->unk_1c[5] = ref->armour_values[4];
                ref->unk_1c[6] = 0;
                ref->unk_1c[7] = soldier->initial[0] / 3;
                ref->unk_1c[8] = 0;
                ref->psi_skill = soldier->initial[9];
                ref->rank = soldier->rank;
                ref->energy_shift = 1;
                ref->field_2e = 0;
                ref->height = 0;
                ref->unk_30 = 3;
                ref->stand_height = 22;
                ref->kneel_height = 14;
                ref->base_height = 0;
                ref->radius = 3;
                ref->left_hand = 0xff;
                ref->right_hand = 0xff;
                ref->strike_accuracy = soldier->initial[7] + soldier->gained[7];
                ref->psi_strength = soldier->initial[8];
                ref->morale = 100;
                ref->morale_loss_rate = soldier->initial[10]
                    - soldier->gained[8];
                ref->morale_state = 0;
                ref->walk_step = 4;
                ref->walk_phase = 0;
                ref->unk_2b = 0;
                for (j = 0; j < 6; j++) {
                    ref->wounds[j] = 0;
                }
                ref->unk_47[0] = 16;
                ref->unk_47[1] = 0;
                ref->soldier_index = i;
                ref->kills = soldier->kills;
                ref->missions = soldier->missions;
                ref->reactions_xp = 0;
                ref->firing_xp = 0;
                ref->melee_xp = 0;
                ref->throwing_xp = 0;
                ref->psi_xp = 0;
                ref->morale_xp = 0;
                ref->unk_26[1] = soldier->value;
                strcpy(ref->name, soldier->name);
                ref->is_raised = 0;
                ref->has_turret = 0;
                ref->bit_0 = 0;
                ref->bit_2 = 0;
                ref->is_kneeling = 0;
                ref->damage_turns = 0;
                ref->is_female = soldier->female;
                ref->sprite_no = soldier->look;
                ref->attack_index = 0xff;
                ref->shots_left = 0;
                if (mission_state.mission_mode > 1
                    && mission_state.mission_mode != MODE_SINGLE) {
                    pos->y = -1;
                } else {
                    pos->y = crew_places[kind][place_index].y
                        + geodata_block[0].placed[0].x10;
                    pos->x = crew_places[kind][place_index].x
                        + geodata_block[0].placed[0].y10;
                    pos->level = crew_places[kind][place_index].level
                        + geodata_block[0].levels - 3;
                }
                pos->side = 0;
                pos->turns_counted = 0xff;
                pos->is_active = 1;
                pos->in_group = 0;
                pos->bit_6 = 0;
                uniref_count++;
                unipos_count++;
                place_index++;
                ref++;
                pos++;
            }
        }
    }

    if (mission_state.mission_mode == MODE_BASE) {
        base = &baselist[location[slot].unit];
        n = 0;
        for (i = 0; i < GRID; i++) {
            for (j = 0; j < GRID; j++) {
                if (n < 5 && base->module[i][j] == STORES_MODULE
                    && base->days_left[i][j] == 0) {
                    pts[n].y = i * CELL_SIZE;
                    pts[n].x = j * CELL_SIZE;
                    n++;
                }
            }
        }
    }
    if (mission_state.mission_mode == MODE_GRID) {
        n = 0;
        for (i = 0; i < GRID; i++) {
            for (j = 0; j < GRID; j++) {
                if (geodata_block[0].cell[geodata_block[0].height * i + j]
                    == STORES_CELL) {
                    pts[n].y = i * CELL_SIZE;
                    pts[n].x = j * CELL_SIZE;
                    n++;
                }
            }
        }
    }
    /*
     * No point found gives -1: the picks below then read outside of pts.
     * The original does the same (a base with items but no finished store).
     */
    last = n - 1;

    for (i = 0; i < LOAD_KINDS; i++) {
        if (mission_state.mission_mode == MODE_BASE) {
            load_count = base->stores[FIRST_LOAD + i];
        } else {
            load_count = craft->carried_items[TANK_KINDS + i];
        }
        if (load_count == 0 || i == UNSHOWN_ITEM) {
            continue;
        }
        for (j = 0; j < load_count; j++) {
            if (obposref_count < OBJECT_LIMIT) {
                if (mission_state.mission_mode == MODE_BASE) {
                    base->stores[FIRST_LOAD + i] --;
                }
                obj->kind = i;
                if (mission_state.mission_mode > 1
                    && mission_state.mission_mode != MODE_SINGLE) {
                    a = random_upto(last);
                    b = random_upto(15);
                    y = pts[a].y + cell_offsets[b].y;
                    x = pts[a].x + cell_offsets[b].x;
                    level = 0;
                } else {
                    y = crew_places[kind][0].y
                        + geodata_block[0].placed[0].x10;
                    x = crew_places[kind][0].x
                        + geodata_block[0].placed[0].y10;
                    level = crew_places[kind][0].level
                        + geodata_block[0].levels - 3;
                }
                obj->cell[0] = y;
                obj->cell[1] = x;
                obj->cell[2] = level;
                obj->entry_index = -1;
                obj->key = -1;
                if (kind_table[i].is_ammo != 0) {
                    obj->flag_08 = kind_table[i].rounds;
                } else {
                    obj->flag_08 = 0;
                }
                obj->field_09[0] = 0;
                obj->field_09[1] = 0;
                if (obj->kind == ITEM_WITH_THREE) {
                    obj->flag_08 = 10;
                    obj->field_09[0] = 10;
                    obj->field_09[1] = 10;
                }
                obj->is_marked = 1;
                obj->is_flagged = 0;
                obj->is_shown = 0;
                obj->bit_3 = 0;
                obposref_count++;
                obj++;
            }
        }
    }
}
