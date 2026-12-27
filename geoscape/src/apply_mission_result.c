#include <malloc.h>
#include "game.h"

#define POSITION_COUNT 80 /* entries of unipos.dat, units of uniref.dat */
#define OBJECT_COUNT 170 /* entries of obpos2.dat */
#define SLOT_COUNT 50
#define SQUARES 6 /* a base is 6 x 6 squares */
#define NO_SOLDIER 0xff
#define NO_MODULE -1
#define STORE_VEHICLES 10 /* stores[10 + kind]: vehicles of each kind */
#define STORE_OBJECTS 15 /* stores[15 + kind]: objects brought home */
#define STORE_FOUND 80 /* stores[80 + n]: the n-th collected value */
#define KIND_BULK 0x2d /* kind that comes in lots of 50 */
#define BULK_LOT 50
#define KIND_ALIEN_FIRST 0x32
#define KIND_ALIEN_LAST 0x3a
#define STORE_LIMIT 0x7d00 /* stores do not grow past 32000 */
#define FACILITY_LAB 8
#define PICTURE_BACK 1
#define COLOUR_BOX 0x86

/*
 * The days until a soldier who lost so many points of health is well again:
 * half of the points, and up to as many days more by chance. Inferred: the
 * original has this code in place, and there the difference is taken as an
 * int and cut to 16 bits before both uses, as for a parameter.
 */
static int days_to_recover(short wound)
{
    return random_upto(wound) + wound / 2;
}


/*
 * @000319d0: applies the result of a tactical mission. Reads the unit
 * files that the mission wrote (unitpos, uniref2, obpos2) and gives every
 * soldier his outcome: the dead are struck off, the survivors count the
 * mission and improve their abilities, the wounded recover. Objects that
 * were brought back go into the stores of the base, alien objects into the
 * list of captures, and the craft that flew the mission goes home or is
 * lost, depending on mission_mode (the kind of mission) and mission_outcome.
 */
void apply_mission_result(void)
{
    short r;
    short found_lab;
    struct base_rec *rec;
    short c;
    short n;
    short j;
    struct soldier_rec *soldier;
    short w;
    short level;
    short base;
    short region;
    short room;
    short type;
    short total;
    short x;
    short craft_slot;
    unsigned short boost;
    struct battle_unit *unit;
    short base_slot;
    short kind;
    struct slot_entry *entry;
    short released = 0;
    short q;
    short is_new;
    short lost = 0;
    short craft;
    short i;
    short b;
    struct entry14 *pos;

    clear_screen(1);
    set_palette_set(1);
    load_background_picture(PICTURE_BACK);
    load_palette_set(1);
    unipos_recs = _nmalloc(0x460);
    obposref_recs = _nmalloc(0xaa0);
    uniref_recs = _nmalloc(0x26c0);
    load_data_file(unipos_recs, "missdat/unitpos.dat");
    load_data_file(uniref_recs, "missdat/uniref2.dat");
    load_data_file(obposref_recs, "missdat/obpos2.dat");

    craft_slot = mission_state.first_slot;
    if (mission_state.mission_mode == 2) {
        base_slot = craft_slot;
        base = location[base_slot].unit;
    } else {
        craft = location[craft_slot].unit;
        base_slot = craftlist[craft].base_slot;
        base = location[base_slot].unit;
    }

    /* Every unit of the mission, one by one; the four parts of a big unit
    * count once. */
    promotions_on = 0;
    pos = unipos_recs;
    i = 0;
    for (j = 0; j < POSITION_COUNT; pos++, j++) {
        if (pos->in_group && pos->part != 0) {
            continue;
        }
        unit = uniref_recs + i++;
        if (pos->side == 0) {
            if (pos->in_group) {
                /* A vehicle: counted into the stores of the base. */
                if (pos->is_active) {
                    baselist[base].stores[unit->field_2e + STORE_VEHICLES]++;
                    if (unit->field_2e == 0) {
                        baselist[base].stores[93] += unit->shots_left;
                    }
                    if (unit->field_2e == 1) {
                        baselist[base].stores[94] += unit->shots_left;
                    }
                    if (unit->field_2e == 4) {
                        baselist[base].stores[95] += unit->shots_left;
                    }
                }
            } else if (unit->soldier_index != NO_SOLDIER) {
                if (unit->health == 0 || !pos->is_active) {
                    /* Dead, or left behind. */
                    soldierlist[unit->soldier_index].rank = -1;
                    soldierlist[unit->soldier_index].in_psi_lab = 0;
                } else {
                    soldier = soldierlist + unit->soldier_index;
                    soldier->missions += 1;
                    soldier->kills = unit->kills;
                    soldier->value += 1;
                    total = unit->reactions_xp + unit->firing_xp;
                    total += unit->melee_xp;
                    total += unit->morale_xp + unit->psi_xp;
                    if (total != 0) {
                        promotions_on = 1;
                        if (soldier->rank == 0) {
                            soldier->rank = 1;
                        }
                        room = 80 - (soldier->initial[0] + soldier->gained[0]);
                        if (room > 0) {
                            soldier->gained[0] += random_upto(room / 10 + 2);
                        }
                        room = 60 - (soldier->gained[1] + soldier->initial[1]);
                        if (room > 0) {
                            soldier->gained[1] += random_upto(room / 10 + 2);
                        }
                        room = 70 - (soldier->initial[4] + soldier->gained[4]);
                        if (room > 0) {
                            soldier->gained[4] += random_upto(room / 10 + 2);
                        }
                        room = 100
                                - (soldier->initial[2] + soldier->gained[2]);
                        if (room > 0) {
                            soldier->gained[2] += random_upto(room / 15 + 2);
                        }
                    }
                    if (soldier->initial[3] + soldier->gained[3] < 100
                            && unit->reactions_xp != 0) {
                        if (unit->reactions_xp > 10) {
                            boost = 4;
                        } else if (unit->reactions_xp > 5) {
                            boost = 3;
                        } else if (unit->reactions_xp > 2) {
                            boost = 2;
                        } else {
                            boost = 1;
                        }
                        soldier->gained[3] += random_upto(boost) + boost / 2;
                    }
                    if (soldier->initial[5] + soldier->gained[5] < 120
                            && unit->firing_xp != 0) {
                        if (unit->firing_xp > 10) {
                            boost = 4;
                        } else if (unit->firing_xp > 5) {
                            boost = 3;
                        } else if (unit->firing_xp > 2) {
                            boost = 2;
                        } else {
                            boost = 1;
                        }
                        soldier->gained[5] += random_upto(boost) + boost / 2;
                    }
                    if (soldier->gained[7] + soldier->initial[7] < 120
                            && unit->melee_xp != 0) {
                        if (unit->melee_xp > 10) {
                            boost = 4;
                        } else if (unit->melee_xp > 5) {
                            boost = 3;
                        } else if (unit->melee_xp > 2) {
                            boost = 2;
                        } else {
                            boost = 1;
                        }
                        soldier->gained[7] += random_upto(boost) + boost / 2;
                    }
                    if (soldier->initial[6] + soldier->gained[6] < 120
                            && unit->throwing_xp != 0) {
                        if (unit->throwing_xp > 10) {
                            boost = 4;
                        } else if (unit->throwing_xp > 5) {
                            boost = 3;
                        } else if (unit->throwing_xp > 2) {
                            boost = 2;
                        } else {
                            boost = 1;
                        }
                        soldier->gained[6] += random_upto(boost) + boost / 2;
                    }
                    if (soldier->initial[9] < 100 && unit->psi_xp != 0) {
                        if (unit->psi_xp > 10) {
                            boost = 4;
                        } else if (unit->psi_xp > 5) {
                            boost = 3;
                        } else if (unit->psi_xp > 2) {
                            boost = 2;
                        } else {
                            boost = 1;
                        }
                        soldier->initial[9] += random_upto(boost) + boost / 2;
                    }
                    if (soldier->initial[10] - soldier->gained[8] > 1
                            && unit->morale_xp
                            > (unsigned short)random_upto(10)) {
                        soldier->gained[8]++;
                    }
                    if (unit->health < unit->max_health) {
                        /* Wounded: out of the craft for a while. */
                        soldier->recovery_days = days_to_recover(
                                unit->max_health - unit->health);
                        soldier->craft_before = soldier->craft;
                        soldier->craft = -1;
                    }
                }
            }
        } else if (unit->soldier_index != NO_SOLDIER) {
            soldierlist[unit->soldier_index].rank = -1;
        }
    }

    if (mission_state.mission_outcome >= 2) {
        location[craft_slot].kind = 0;
        if (mission_state.mission_mode == 2) {
            remove_base(craft_slot);
        } else {
            mission_state.mission_score[12].count = 1;
            mission_state.mission_score[12].points =
                    unit_kind_table[craftlist[craft].kind].field_02;
            craftlist[craft].kind = -1;
            slots_at_work--;
            slots_flying--;
        }
    } else if (mission_state.mission_mode == 2) {
        b = location[craft_slot].unit;
        rec = &baselist[b];
        for (n = 0; n < SQUARES; n++) {
            for (w = 0; w < SQUARES; w++) {
                if (rec->module[n][w] != NO_MODULE
                        && rec->days_left[n][w] == 0) {
                    if ((rec->module[n][w] >= 2 && rec->module[n][w] <= 6)
                            || (rec->module[n][w] >= 9
                            && rec->module[n][w] <= 15)) {
                        if (mission_state.module_counts[n][w] == 0) {
                            rec->module[n][w] = NO_MODULE;
                        }
                    }
                }
            }
        }
        mark_base_cells(b);
        for (i = 0; i < SQUARES; i++) {
            for (c = 0; c < SQUARES; c++) {
                if (rec->module[i][c] != NO_MODULE
                        && access_lift_cells[i][c] == 0) {
                    rec->module[i][c] = NO_MODULE;
                }
            }
        }
        clear_base_state(craft_slot, b);
        update_base_detection(b);
    }

    if (mission_state.mission_mode < 1) {
        if (mission_state.mission_outcome == 1
                || mission_state.mission_outcome == 3) {
            released = 1;
            if (location[mission_state.second_slot].kind == 1
                    || location[mission_state.second_slot].kind == 6) {
                if (location[mission_state.second_slot].is_hidden) {
                    hidden_flying--;
                }
                slots_flying--;
            }
            location[mission_state.second_slot].kind = 0;
            b = location[mission_state.second_slot].unit;
            craftlist[b].kind = -1;
        } else {
            location[mission_state.second_slot].travel_time = 1;
        }
        if (mission_state.is_crash_site != 0) {
            released = 1;
            location[mission_state.second_slot].kind = 0;
            b = location[mission_state.second_slot].unit;
            craftlist[b].kind = -1;
        }
    }
    if (mission_state.mission_mode == 3) {
        if (mission_state.mission_outcome == 1
                || mission_state.mission_score[4].count != 0) {
            released = 1;
            location[mission_state.second_slot].kind = 0;
        }
    }
    if (mission_state.mission_mode == 1) {
        released = 1;
        location[mission_state.second_slot].kind = 0;
        craftlist[(short)location[mission_state.second_slot].unit].kind = -1;
    }
    if (mission_state.mission_mode == 2) {
        region = find_region(location[craft_slot].longitude,
                location[craft_slot].latitude);
        if (region >= 0 && region < 12) {
            xbase_marks[region].found = 0;
        }
    }
    if (released != 0) {
        for (r = 0; r < SLOT_COUNT; r++) {
            entry = &location[r];
            if (entry->kind == 2
                    && craftlist[entry->unit].active == 1
                    && craftlist[entry->unit].slot ==
                    mission_state.second_slot) {
                detach_slot(r);
            }
        }
    }

    /* The objects the soldiers brought back. */
    bulk_lots = 0;
    for (i = 0; i < OBJECT_COUNT; i++) {
        kind = obposref_recs[i].kind;
        if (kind == -1 || kind == 0x3b || kind == 0x3c) {
            continue;
        }
        if (kind == 0x3e) {
            kind = 0x3c;
        } else if (kind == 0x42) {
            kind = 0x3b;
        } else {
            if (kind >= KIND_ALIEN_FIRST && kind <= KIND_ALIEN_LAST
                    && obposref_recs[i].bit_3) {
                /* An alien object: kept only when the base has a lab. */
                found_lab = 0;
                for (q = 0; q < SQUARES; q++) {
                    for (x = 0; x < SQUARES; x++) {
                        if (baselist[base].module[q][x] == FACILITY_LAB
                                && baselist[base].days_left[q][x] == 0) {
                            found_lab = 1;
                            /* GOTO: leaves both loops */
                            goto searched;
                        }
                    }
                }
searched:
                type = kind - 0x31;
                level = obposref_recs[i].field_09[1];
                is_new = 0;
                if ((up_table[64 + 2 * type].flags & 2) == 0) {
                    is_new = 1;
                }
                if (level == 5) {
                    for (n = 0x5b; n < 0x63; n++) {
                        if ((up_table[n].flags & 2) == 0) {
                            is_new = 1;
                        }
                    }
                }
                if (level == 4) {
                    for (n = 0x42; n < 0x58; n++) {
                        if ((up_table[n].flags & 2) == 0) {
                            is_new = 1;
                        }
                    }
                }
                if (level == 3) {
                    for (n = 0x6c; n < 0x74; n++) {
                        if ((up_table[n].flags & 2) == 0) {
                            is_new = 1;
                        }
                    }
                }
                if (level == 2 && (up_table[89].flags & 2) == 0) {
                    is_new = 1;
                }
                if (level == 1 && (up_table[90].flags & 2) == 0) {
                    is_new = 1;
                }
                if (type == 3
                        && (research_table[40].flags_0a & 1) == 0) {
                    is_new = 1;
                }
                if (type == 1 && level < 3
                        && (research_table[40].flags_0a & 1) == 0) {
                    is_new = 1;
                }
                if (found_lab != 0 && is_new != 0) {
                    for (n = 0; n < SLOT_COUNT; n++) {

                        if (alienstore[n].first == 0) {
                            alienstore[n].first = kind - 0x31;
                            level = obposref_recs[i].field_09[1];
                            alienstore[n].field_0b = 0;
                            alienstore[n].second = level;
                            alienstore[n].base = base_slot;
                            break;
                        }
                    }
                    continue;
                }
                if (found_lab == 0) {
                    lost = 1;
                }
            }
            if (kind >= 0x1f && (kind <= 0x21 || kind >= 0x3d)) {
                continue;
            }
        }
        if (baselist[base].stores[STORE_OBJECTS + kind] >= STORE_LIMIT) {
            continue;
        }
        if (kind_table[kind].is_ammo != 0
                && obposref_recs[i].flag_08 !=
                kind_table[kind].rounds) {
            continue;
        }
        if (kind == KIND_BULK) {
            baselist[base].stores[STORE_OBJECTS + kind] += BULK_LOT;
            bulk_lots++;
        } else {
            baselist[base].stores[STORE_OBJECTS + kind]++;
        }
    }

    for (j = 0; j < 10; j++) {
        if (mission_state.mission_data[j] != 0) {
            if (j == 8) {
                mission_state.mission_data[j] /= 5;
            }
            baselist[base].stores[STORE_FOUND + j] +=
                    mission_state.mission_data[j];
        }
    }

    if (lost) {
        draw_box(0x14, 0x20, 0xa0, 0x100, COLOUR_BOX);
        text_centre_x = 0xa0;
        text_wrap_width = 0xf0;
        text_centre_y = 0x5a;
        draw_text(game_text[855], COLOUR_BOX, 0x40, 0x50, 0);
        draw_button(0x9a, 0x64, 0x12, 0x78, COLOUR_BOX, game_text[77]);
        copy_to_screen(1);
        wait_for_flag();
        while (poll_button_click() == 0) {
        }
        mission_state.mission_score[1].count += 1;
        mission_state.mission_score[2].count -= 1;
    }
    _nfree(uniref_recs);
    _nfree(unipos_recs);
    _nfree(obposref_recs);
}
