#include "game.h"

#define NO_SLOT (-1)
#define CHANCE_BASE 10
#define REACH 4
#define SOUND_VOLUME 0x3f
#define SOUND_PAN 160
#define STRIKE_COST 15
#define VIEW_BYTES 0xb400

/*
 * @0001ae50: the current unit attacks nearest_entry from close by. The
 * chance comes from the best key slot, or from the unit itself when there is
 * none, and from the number of marked units, the health and aggression. A unit
 * that is too far away walks there first. It turns to the target and strikes
 * while its time units last, the target has health and is still active. The
 * side that is hit follows from the two facings; these are 0 to 7, so one of
 * the four tests always holds. The result of the second offset_direction call
 * is not used.
 * Inferred, they leave no code of their own: cases 12 and 17 written apart,
 * and the last `else` that sets x again.
 */
void unit_fires_at_spot(void)
{
    short x;
    short slot;
    short side;
    short turn;
    short reached;
    short chance;
    struct key_slot *key;
    short y;
    struct battle_item_kind *kind;
    short sound;
    short hit;
    struct battle_unit *target;
    short i;
    short percent;
    short amount;

    sound = 26;
    if (nearest_entry == NULL) {
        return;
    }
    slot = rate_key_slots();
    if (slot == NO_SLOT && DAT_00075724 == 0) {
        return;
    }
    key = &key_slots[slot];
    kind = &item_kinds[key->kind];
    if ((kind->field_2f == 0 || kind->is_gun != 0) && DAT_00075724 == 0) {
        return;
    }
    chance = CHANCE_BASE;
    if (slot == NO_SLOT) {
        attack_table_kind = 6;
        amount = current_unit->load_limit;
        attack_damage = amount;

        switch (current_unit->unit_kind) {
            case 10:
                sound = 47;
                break;
            case 11:
                sound = 46;
                break;
            case 12:
                sound = 45;
                break;
            case 17:
                sound = 45;
                break;
        }
    } else {
        amount = kind->rounds;
        attack_damage = amount;
        attack_table_kind = kind->attack_kind;
    }
    target = nearest_entry->source;
    percent = kind_percent[attack_table_kind][target->armour_kind];
    amount = amount * percent / 100;
    if (amount > 50) {
        chance += (amount - 50) / 2;
    }

    if (number_box_count > 1) {
        if (DAT_00075722 == 0) {
            chance -= (number_box_count - 1) * 5;
        } else {
            chance -= (number_box_count - 1) * 20;
        }
    }

    if (current_unit->health < current_unit->max_health * 2 / 3
            && DAT_00075722 != 0) {
        return;
    }
    if (chance <= 0) {
        return;
    }
    if (current_unit->aggression == 2) {
        chance += 20;
    }
    if (current_unit->aggression == 0) {
        chance -= 20;
    }
    if (DAT_00075722 == 0) {
        chance += 25;
    }
    if (random_upto(100) >= chance) {
        return;
    }
    if (slot != NO_SLOT && !current_entry->in_group && key->hand != 0) {
        mark_slot_for_current_entry(slot);
    }
    reached = 0;
    if (current_entry->in_group) {
        for (i = 0; i < 4; i++) {
            if (setup_line_and_sum(current_entry[i].y, current_entry[i].x,
                    nearest_entry->y, nearest_entry->x) < REACH
                    && current_entry->level == nearest_entry->level) {
                walk_result = 0;
                reached = 1;
                break;
            }
        }
    } else if (setup_line_and_sum(current_y, current_x, nearest_entry->y,
            nearest_entry->x) < REACH
            && current_entry->level == nearest_entry->level) {
        walk_result = 0;
        reached = 1;
    }

    if (reached == 0) {
        if (reserve_time_units == 0) {
            reserve_time_units = 1;
        }
        time_reserve = 0;
        walking = 1;

        walk_unit_path(nearest_entry->y, nearest_entry->x,
                nearest_entry->level);
        walking = 0;
        if (reserve_time_units == 1) {
            reserve_time_units = 0;
        }
    }
    if (walk_result != 0) {
        return;
    }
    hit = current_unit->strike_accuracy;
    hit = hit * current_unit->health / current_unit->max_health;
    if (slot != NO_SLOT) {
        hit = kind->strike_accuracy * hit / 100;
    }

    turn_unit_toward(current_entry,
            offset_direction(current_y, current_x, nearest_entry->y,
            nearest_entry->x));

    turn = target->facing - current_unit->facing;
    if (turn < 0) {
        turn += 8;
    }
    turn = turn / 2;
    if (turn == 0) {
        side = 3;
    }
    if (turn == 1) {
        side = 2;
    }
    if (turn == 2) {
        side = 0;
    }
    if (turn == 3) {
        side = 1;
    }

    if (nearest_entry->y < current_y) {
        y = nearest_entry->y + 1;
        x = nearest_entry->x;
        if (x < current_x) {
            x++;
        } else if (x > current_x) {
            x--;
        } else {
            x = nearest_entry->x;
        }
    } else {
        if (nearest_entry->y > current_y) {
            y = nearest_entry->y - 1;
            x = nearest_entry->x;
            if (x < current_x) {
                x++;
            } else if (x > current_x) {
                x--;
            } else {
                x = nearest_entry->x;
            }
        } else {
            y = nearest_entry->y;
            x = nearest_entry->x;
            if (x < current_x) {
                x++;
            } else {
                x--;
            }
        }
    }

    offset_direction(y, x, nearest_entry->y, nearest_entry->x);

    if (test_line_between_entries(nearest_entry) == 0) {
        return;
    }
    if (nearest_entry->side == 0) {
        current_entry->taken_over = 1;
    }
    cursor_entry = nearest_entry;
    marked_index = nearest_index;
    if (current_unit->unit_kind == 11 && !nearest_entry->in_group
            && !nearest_entry->bit_6) {
        DAT_00071c48 = 1;
    }
    while (current_unit->time_units >= STRIKE_COST && target->health != 0
            && nearest_entry->is_active) {
        play_sound(sound, SOUND_VOLUME, SOUND_PAN);
        current_unit->time_units -= STRIKE_COST;
        target_y = nearest_entry->y;
        target_x = nearest_entry->x;
        target_z = nearest_entry->level;
        if ((current_entry->taken_over || cursor_entry->taken_over)
                && current_entry->taken_over) {
            set_origin(nearest_entry->y, nearest_entry->x,
                    nearest_entry->level);
            for (hit_anim_left = 4; hit_anim_left > 0; hit_anim_left--) {
                draw_view_window();
                copy_screen_range(1, screen, screen + VIEW_BYTES);
            }
            draw_view_window();
            copy_screen_range(1, screen, screen + VIEW_BYTES);
        }
        if (hit >= random_upto(100)) {
            apply_damage(side, 1);
        }
        if ((current_entry->taken_over || cursor_entry->taken_over)
                && (DAT_00071c48 == 0 || target->health != 0)) {
            draw_view_window();
            copy_screen_range(1, screen, screen + VIEW_BYTES);
        }
    }
    if (current_unit->unit_kind == 10) {
        cursor_y = nearest_entry->y;
        cursor_x = nearest_entry->x;
        cursor_z = nearest_entry->level;
        cursor_tile_type = 0;
        ignite_cell(cursor_y, cursor_x, cursor_z, 15);
        damage_cursor_cell();
    }
    if (DAT_00071c48 != 0) {
        init_monster_entry(marked_index, 1);
        draw_view_window();
        copy_screen_range(1, screen, screen + VIEW_BYTES);
    }
    DAT_00071c48 = 0;
    current_unit->move_done = 1;
}
