#include "game.h"

/*
 * @00017550: rolls the chance of an action on entry current_index against the
 * cost of the action. The cost is 20 plus 10 for each step of the value
 * from choose_attack_mode (or the unit's aggression when DAT_00075724 is set),
 * plus 15 for each point of aggression, with the distance from the target
 * column and row and the result of count_sector_entries for kind 3 units.
 * Returns 1 when the roll (0 to 99) is below the cost. `steps` also takes the
 * result of count_sector_entries; that is inferred from the registers.
 */
short roll_action(short index, short level)
{
    short steps;
    short cost;
    short hit;

    hit = 0;
    if (can_unit_attack(current_index) != 0 ||
            current_unit->plan == 3 || DAT_00075724 != 0) {
        reserve_time_units = 12;
        if (DAT_00075724 != 0) {
            steps = current_unit->aggression;
        } else {
            steps = choose_attack_mode(level);
        }
        if (steps != 0 || current_unit->plan == 3) {
            cost = 20 + steps * 10;
            cost += current_unit->aggression * 15;
            if (current_unit->plan == 3) {
                steps = count_sector_entries(current_x, current_y, current_z);
                sector_entries = steps;
                if (sector_entries != 0) {
                    cost += 60;
                } else {
                    cost -= 30;
                }
            }
            if (current_unit->plan == 2) {
                cost += 40;
            }
            cost -= 10 * (index - 1);
            cost += (sector_entries - 1) * 10;
            if ((unsigned short)random_upto(100) < cost) {
                hit = 1;
            }
        }
    }
    return hit;
}
