#include "game.h"

#define ENTRY_COUNT 80
#define SLOT_COUNT 170

/* lines of the score of the battle */
#define SCORE_0            0     /* counted during the battle */
#define SCORE_ITEMS        1     /* item kinds 0x32 to 0x3c */
#define SCORE_CAPTURED     2     /* the same with an entry in them */
#define SCORE_UNKNOWN      3     /* items that are not researched yet */
#define SCORE_TARGET       4     /* mission 3: every cell of type 3 is gone */
#define SCORE_OTHERS_LOST  5     /* entries of side 2 that are gone */
#define SCORE_6            6     /* counted during the battle */
#define SCORE_OTHERS       7     /* entries of side 2 that are left */
#define SCORE_8            8     /* counted during the battle */
#define SCORE_9            9     /* always 0 */
#define SCORE_REMOVED      10    /* units taken out of the entries here */
#define SCORE_11           11    /* counted during the battle */
#define SCORE_LOST         12    /* the battle is lost */

/*
 * @0002b050: end of a battle, count up the result. The entries are counted
 * by side; units and things left behind are taken away; the lines of
 * mission_score are filled (a count and its points each). mission_outcome is
 * 3: no one left on either side, 2: no unit of ours left, 1: only the other
 * side is gone, 0: both are left. Then the objects on the map are counted in
 * mission_data by target type (from 2 on), in a base also the modules that
 * still stand, and the mission files are written. Nothing is done while both
 * sides stand and neither mission_aborted nor DAT_00073ec2 ends the battle.
 */
void tally_battle_result(void)
{
    short type;
    struct entry14 *entry;
    short count_b;
    short sum_a;
    short x;
    short z;
    struct key_slot *slot;
    short n;
    struct mcd_rec *terrain;
    short k;
    short others;
    short sum_b;
    short kind;
    short y;
    short zero;
    short removed;
    short left;
    short sum_c;
    short count_a;
    short nothing_lost;
    short alive;
    unsigned char *p;
    short count_c;
    short i;
    short j;

    left = 0;
    alive = 0;
    others = 0;
    zero = 0;
    removed = 0;
    count_a = 0;
    count_b = 0;
    count_c = 0;
    sum_a = 0;
    sum_b = 0;
    sum_c = 0;
    entry = entries;
    for (i = 0; i < ENTRY_COUNT; entry++, i++) {
        if (entry->is_active && (!entry->in_group || entry->part == 0)) {
            if (entry->side == 1) {
                if (!entry->bit_6) {
                    left = 1;
                }
            } else if (entry->side == 0) {
                if (!entry->bit_6) {
                    alive++;
                } else {
                    left = 1;
                }
            } else if (entry->side == 2) {
                others++;
            }
        }
    }
    if (mission_state.mission_mode == 5 && DAT_00073ec2 == 0) {
        left++;
    }
    if (alive != 0 && left != 0 && mission_aborted == 0 && DAT_00073ec2 == 0) {
        return;
    }

    mission_state.mission_score[SCORE_0].count = lost_side1_count;
    mission_state.mission_score[SCORE_0].points = lost_side1_points;
    mission_state.mission_score[SCORE_8].count = lost_side0_count;
    mission_state.mission_score[SCORE_8].points = lost_side0_points;
    mission_state.mission_score[SCORE_11].count = lost_side0_group_count;
    mission_state.mission_score[SCORE_11].points = lost_side0_group_points;

    if (mission_state.mission_mode == 3) {
        if (alive != 0 && left == 0) {
            nothing_lost = 1;
        } else {
            p = (unsigned char *)map;
            nothing_lost = 1;
            for (z = 0; z < grid_levels; z++) {
                for (y = 0; y < grid_height; y++) {
                    for (x = 0; x < grid_width; x++) {
                        for (j = 0; j < 4; j++) {
                            n = *p++;
                            if (n != 0 && mcd_records[n].target_type == 3) {
                                nothing_lost = 0;
                                break;
                            }
                        }
                    }
                }
            }
        }
        mission_state.mission_score[SCORE_TARGET].count = nothing_lost;
        if (nothing_lost) {
            mission_state.mission_score[SCORE_TARGET].points = 500;
        }
    }

    if (alive == 0
            || (mission_aborted != 0 && mission_state.mission_mode == 2)) {
        for (i = 0, slot = key_slots; i < SLOT_COUNT; i++, slot++) {
            slot->kind = -1;
        }
    } else if (mission_aborted != 0) {
        for (i = 0, slot = key_slots; i < SLOT_COUNT; i++, slot++) {
            if (slot->kind != -1) {
                if (slot->entry_index != -1) {
                    entry = &entries[slot->entry_index];
                    kind = *cell_address(entry->x, entry->y,
                                                           entry->level);
                    terrain = &mcd_records[kind];
                    if ((terrain->target_type != 1
                                && mission_state.mission_mode != 4)
                            || (terrain->target_type != 13
                                && mission_state.mission_mode == 4)) {
                        slot->kind = -1;
                    }
                } else {
                    k = *cell_address(slot->cell[1],
                            slot->cell[0], slot->cell[2]);
                    terrain = &mcd_records[k];
                    if (terrain->target_type != 1) {
                        slot->kind = -1;
                    }
                }
            }
        }
        entry = entries;
        for (i = 0; i < ENTRY_COUNT; entry++, i++) {
            if (entry->is_active && entry->side == 0
                    && (!entry->in_group || entry->part == 0)) {
                kind = *cell_address(entry->x, entry->y,
                                                       entry->level);
                terrain = &mcd_records[kind];
                if ((terrain->target_type != 1
                            && mission_state.mission_mode != 4)
                        || (terrain->target_type != 13
                            && mission_state.mission_mode == 4)
                        || (mission_aborted != 0
                            && mission_state.mission_mode == 2)) {
                    entry->is_active = 0;
                    alive -= 1;
                    removed++;
                }
            }
        }
    }

    if ((alive == 0 || mission_aborted != 0) && left != 0) {
        others_lost_count = others_lost_count + others;
        others = 0;
    }
    mission_state.mission_score[SCORE_OTHERS_LOST].count = others_lost_count;
    mission_state.mission_score[SCORE_OTHERS_LOST].points =
        others_lost_count * -30;
    mission_state.mission_score[SCORE_6].count = DAT_00073a8a;
    mission_state.mission_score[SCORE_6].points = DAT_00073a8a * -50;
    mission_state.mission_score[SCORE_OTHERS].count = others;
    mission_state.mission_score[SCORE_OTHERS].points = others * 30;

    /* a slot kept for an entry that is not in the group is set free */
    for (i = 0, slot = key_slots; i < SLOT_COUNT; i++, slot++) {
        if (slot->kind != -1 && slot->bit_3
                && (entry = &entries[slot->rounds_or_fuse])->side == 0) {
            entry->is_active = 1;
            slot->kind = -1;
        }
    }
    mission_state.mission_score[SCORE_9].count = zero;
    mission_state.mission_score[SCORE_9].points = zero * -10;
    entry = entries;
    for (k = 0; k < ENTRY_COUNT; entry++, k++) {
        if (entry->is_active && (!entry->in_group || entry->part == 0)
                && entry->side == 1 && entry->bit_6) {
            removed++;
            entry->side = 0;
            entry->is_active = 0;
        }
    }
    mission_state.mission_score[SCORE_REMOVED].count = removed;
    mission_state.mission_score[SCORE_REMOVED].points = removed * -20;

    for (n = 0, slot = key_slots; n < SLOT_COUNT; n++, slot++) {
        kind = slot->kind;
        if (kind != -1 && kind != 0x3b && kind != 0x3c) {
            k = item_kinds[kind].score_value;
            if (kind == 0x42) {
                kind = 0x3b;
            } else if (kind == 0x3e) {
                kind = 0x3c;
            }
            if (kind >= 0x32 && kind <= 0x3c) {
                if (slot->bit_3 && kind <= 0x3a) {
                    count_b++;
                    k = item_kinds[kind].score_value;
                    sum_b += k * 2;
                } else {
                    count_a++;
                    sum_a += k;
                }
            } else if (kind >= 0x22 && kind <= 0x31
                       && mission_state.item_known[kind - 0x22] == 0) {
                count_c++;
                k = item_kinds[kind].score_value;
                sum_c += k;
            }
        }
    }
    mission_state.mission_score[SCORE_ITEMS].count = count_a;
    mission_state.mission_score[SCORE_ITEMS].points = sum_a;
    mission_state.mission_score[SCORE_CAPTURED].count = count_b;
    mission_state.mission_score[SCORE_CAPTURED].points = sum_b;
    mission_state.mission_score[SCORE_UNKNOWN].count = count_c;
    mission_state.mission_score[SCORE_UNKNOWN].points = sum_c;

    for (i = 0; i < 10; i++) {
        mission_state.mission_data[i] = 0;
    }

    if (alive == 0 && left == 0 && DAT_00073a7a == 0) {
        mission_state.mission_outcome = 3;
    } else if (alive == 0
               || (mission_aborted != 0 && mission_state.mission_mode == 2)) {
        mission_state.mission_outcome = 2;
    } else if (left == 0 && DAT_00073a7a == 0) {
        mission_state.mission_outcome = 1;
    } else {
        mission_state.mission_outcome = 0;
    }
    if (mission_state.mission_outcome >= 2) {
        mission_state.mission_score[SCORE_LOST].count = 1;
    }
    if (mission_state.mission_mode == 5 && DAT_00073ec2 != 0) {
        mission_state.mission_outcome = 1;
    }

    /* base cells per 10 by 10 block of the map, for the final screen */
    if (mission_state.mission_outcome < 2 && mission_state.mission_mode == 2) {
        for (j = 0; j < 6; j++) {
            for (x = 0; x < 6; x++) {
                mission_state.module_counts[j][x] = 0;
            }
        }
        p = (unsigned char *)map + 3;
        for (z = 0; z < grid_levels; z++) {
            for (y = 0; y < grid_height; y++) {
                for (x = 0; x < grid_width; x++) {
                    if (*p != 0) {
                        k = mcd_records[*p].xcom_base;
                        if (k != 0) {
                            mission_state.module_counts[y / 10][x / 10]
                                += k;
                        }
                    }
                    p += 4;
                }
            }
        }
    }

    if (alive != 0 && mission_aborted == 0
            && mission_state.mission_mode != 2) {
        p = (unsigned char *)map;
        for (z = 0; z < grid_levels; z++) {
            for (y = 0; y < grid_height; y++) {
                for (x = 0; x < grid_width; x++) {
                    for (k = 0; k < 4; k++) {
                        type = *p++;
                        if (type != 0) {
                            type = mcd_records[type].target_type;
                            if (type >= 2 && type <= 11) {
                                mission_state.mission_data[type - 2]++;
                            }
                        }
                    }
                }
            }
        }
    }

    if (mission_state.mission_mode == 3) {
        mission_state.mission_data[1] = 0;
        mission_state.mission_data[8] = mission_state.mission_data[8] / 30;
    } else {
        mission_state.mission_data[8] = mission_state.mission_data[8] / 2;
    }
    save_mission_files();
    battle_ended = 1;
}
