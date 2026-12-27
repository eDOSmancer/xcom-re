#include "game.h"

#define NOT_SET 0xff
#define PERCENT 100

/*
 * @000287f0: works out two values for the unit in current_unit, from its
 * record in item_kinds and its entry in unit_attacks. Results go to
 * snap_reserve, auto_reserve and aimed_reserve. The scale is percent.
 */
void calc_unit_modifiers(void)
{
    struct battle_item_kind *rec;
    short b;
    short a;
    short p2 = 0;
    short p1 = 0;
    short d;
    short product;
    short share;
    short units;

    aimed_reserve = 0;
    a = current_unit->right_hand;
    b = current_unit->left_hand;
    if (a != NOT_SET || b != a) {
        if (a != NOT_SET) {
            if (b == NOT_SET) {
                b = a;
            } else if (item_kinds[a].is_gun != 0) {
                if (item_kinds[b].is_gun == 0
                    || current_unit->bit_5 != 0) {
                    b = a;
                }
            }
        }
        rec = &item_kinds[b];
        if (rec->is_gun != 0) {
            if (rec->auto_cost != 0) {
                p1 = current_unit->max_time_units;
                p1 = p1 * rec->auto_cost;
                p1 = p1 / PERCENT;
            }
            if (rec->snap_cost != 0) {
                p2 = rec->snap_cost;
                p2 = p2 * current_unit->max_time_units;
                p2 = p2 / PERCENT;
            }
            if (p1 == 0) {
                p1 = p2;
            }
            if (rec->aimed_cost != 0) {
                aimed_reserve = current_unit->max_time_units * rec->aimed_cost;
                aimed_reserve = aimed_reserve / PERCENT;
            }
        }
    }

    if (current_unit->attack_index != NOT_SET) {
        d = current_unit->attack_index;
        if (unit_attacks[d].auto_accuracy != 0) {
            p1 = unit_attacks[d].auto_cost;
            product = p1 * current_unit->max_time_units;
            p1 = product / PERCENT;
        }
        if (unit_attacks[d].snap_accuracy != 0) {
            units = current_unit->max_time_units;
            share = unit_attacks[d].snap_cost;
            p2 = units * share;
            p2 = p2 / PERCENT;
        }
        if (unit_attacks[d].aimed_accuracy != 0) {
            aimed_reserve = current_unit->max_time_units
                           * unit_attacks[d].aimed_cost;
            aimed_reserve = aimed_reserve / PERCENT;
        }
    }
    snap_reserve = p2;
    auto_reserve = p1;
}


/* @00028a00: does nothing with the number it gets; the original is a
 * lone ret. */
void no_op(short number)
{
}
