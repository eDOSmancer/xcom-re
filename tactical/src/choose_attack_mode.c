#include "game.h"

#define NO_ROW 0xff         /* attack_index: the unit fights with its item */
#define PERCENT 100
#define NEAR 8              /* distances where the preferred mode changes */
#define MIDDLE 25
#define FAR_AWAY 40

/* The unit has the time units for an action that costs `cost` percent. */
#define CAN_PAY(cost) \
    ((cost) != 0 && current_unit->time_units - reserve_time_units \
        >= (cost) * current_unit->max_time_units / PERCENT)

/*
 * @00017eb0: choose the way (1 to 3, 0 for none) in which the current unit
 * attacks a target at `distance`: the first one in the order of preference
 * for this distance that it can pay for. The costs, percentages of
 * max_time_units, and the accuracies come from the unit's row of
 * unit_attacks or from its item. Sets step_cost to the cost in time units
 * and shot_accuracy to the accuracy.
 */
short choose_attack_mode(short distance)
{
    short cost_1;
    short row;
    short mode = 0;
    short accuracy_2;
    short in_right_hand = 0;
    short accuracy_3;
    short cost_2;
    struct battle_item_kind *kind;
    short cost_3;
    short accuracy_1;

    if (current_unit->attack_index != NO_ROW) {
        row = current_unit->attack_index;
        cost_1 = unit_attacks[row].auto_cost;
        cost_2 = unit_attacks[row].snap_cost;
        cost_3 = unit_attacks[row].aimed_cost;
        accuracy_1 = unit_attacks[row].auto_accuracy;
        accuracy_2 = unit_attacks[row].snap_accuracy;
        accuracy_3 = unit_attacks[row].aimed_accuracy;
    } else {
        kind = &item_kinds[*attack_kind_ptr];
        cost_1 = kind->auto_cost;
        cost_2 = kind->snap_cost;
        cost_3 = kind->aimed_cost;
        accuracy_1 = kind->auto_accuracy;
        accuracy_2 = kind->snap_accuracy;
        accuracy_3 = kind->aimed_accuracy;
    }
    if (distance < NEAR) {
        if (CAN_PAY(cost_1)) {
            mode = 1;
        } else if (CAN_PAY(cost_2)) {
            mode = 2;
        } else if (CAN_PAY(cost_3)) {
            mode = 3;
        }
    } else if (distance < MIDDLE) {
        if (CAN_PAY(cost_2)) {
            mode = 2;
        } else if (CAN_PAY(cost_3)) {
            mode = 3;
        } else if (CAN_PAY(cost_1)) {
            mode = 1;
        }
    } else if (CAN_PAY(cost_3)) {
        mode = 3;
    } else if (distance < FAR_AWAY && CAN_PAY(cost_2)) {
        mode = 2;
    }
    if (current_unit->attack_index != NO_ROW) {
        shot_accuracy = current_unit->base_accuracy;
        row = current_unit->health * 25 / current_unit->max_health + 75;
        shot_accuracy = shot_accuracy * row / PERCENT;
    } else {
        if (current_unit->right_hand == *attack_kind_ptr) {
            in_right_hand = 1;
        }
        shot_accuracy = unit_accuracy(current_unit, kind, in_right_hand);
    }
    if (mode == 1) {
        step_cost = cost_1 * current_unit->max_time_units / PERCENT;
        shot_accuracy = shot_accuracy * accuracy_1 / PERCENT;
    }
    if (mode == 2) {
        step_cost = (cost_2 * current_unit->max_time_units) / PERCENT;
        shot_accuracy = shot_accuracy * accuracy_2 / PERCENT;
    }
    if (mode == 3) {
        step_cost = (cost_3 * current_unit->max_time_units) / PERCENT;
        shot_accuracy = shot_accuracy * accuracy_3 / PERCENT;
    }
    return mode;
}
