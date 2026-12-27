#include "game.h"

/* how good a target the entry is: the unit's aim_skill counts for it,
 * distance and the defence of the target against it, and a random part */
#define TARGET_SCORE (aim_skill - dist / 2 + 55 - unit->psi_strength \
                      - unit->psi_skill / 5 + roll)

/*
 * @000191f0: the computer player may take over one of the entries. When the
 * active unit has more than reserve_time_units + 25 time units left, every
 * entry of side 0 that counts (active, not in a group, not taken already, its
 * turns_counted not above the unit's memory_turns) gets a TARGET_SCORE. The
 * best score has to be above the damage of the unit's weapon, or without one
 * above a random number. From 30 on a second roll, with a chance that falls
 * with the target's morale and morale_loss_rate, decides whether
 * try_take_over_unit is called; in all other cases hit_unit_at_entry is.
 */
void take_over_best_entry(void)
{
    struct entry14 *target;
    short best;
    short limit;
    struct battle_unit *victim;
    short roll;
    char go_on;
    int nerve;
    short i;
    short dist;
    struct battle_unit *unit;

    go_on = 0;
    if (store_scaled_field()
            && current_unit->time_units > reserve_time_units + 25) {
        best = -1;
        limit = 0;
        for (i = 0, target = entries; i < 80; i++, target++) {
            if (target->is_active && target->side == 0 && !target->in_group
                    && !target->bit_6
                    && current_unit->memory_turns >= target->turns_counted) {
dist = setup_line_and_sum(current_x, current_y, target->x,
                                          target->y);
                unit = target->source;
                roll = random_upto(50);
                if (TARGET_SCORE > limit) {
                    limit = TARGET_SCORE;
                    best = i;
                }
            }
        }
        if (limit != 0) {
            if (nearest_entry != NULL) {
                load_attack_data(current_index);
                if (limit > attack_damage) {
                    go_on = 1;
                }
            } else if (random_upto(120) + 35 < limit) {
                go_on = 1;
            }
        }
        if (go_on == 0) {
            return;
        }
        play_sound(27, 63, 160);
        if (limit < 30) {
            hit_unit_at_entry(best);
            return;
        }
        target = &entries[best];
        victim = target->source;
        limit = 60;
        if (victim->morale_loss_rate > 6) {
            limit = 75;
        }
        if (victim->morale_loss_rate < 4) {
            limit -= 15;
        }
        if (victim->morale < 40) {
            limit -= 15;
        } else {
            nerve = victim->morale - victim->morale_loss_rate * 10;
            if (nerve < 50) {
                limit += 15;
            }
        }
        if (victim->morale == 0) {
            limit = 0;
        }
        if (random_upto(100) < limit) {
            hit_unit_at_entry(best);
            return;
        }
        try_take_over_unit(best);
    }
}
