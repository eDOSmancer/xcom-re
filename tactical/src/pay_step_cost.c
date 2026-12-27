#include "game.h"

#define RESULT_NO_TIME 1     /* step_result: not enough time units */
#define RESULT_NO_ENERGY 2   /* not enough energy */
#define RESULT_RESERVED 12   /* + mode: the units are reserved for a shot */

/*
 * @00028390: pay for a step of a unit: cost time units, and the cost
 * shifted right by energy_shift in energy. When a mode is chosen that reserves
 * time units, the step must leave that many. Nothing is paid when the unit
 * cannot afford the step; step_result then says why, otherwise it is 0.
 * blocked is always 0: the original tests it, but nothing sets it.
 */
void pay_step_cost(short cost, struct battle_unit *unit)
{
    short energy;
    short reserve;
    short blocked = 0;

    step_result = 0;
    if (cost > unit->time_units) {
        step_result = RESULT_NO_TIME;
    } else {
        energy = cost >> unit->energy_shift;
        if (energy > unit->energy) {
            step_result = RESULT_NO_ENERGY;
            return;
        }
        reserve = reserve_mode;
        if (reserve != 0) {
            if (reserve == 1) {
                reserve = snap_reserve;
            } else if (reserve == 2) {
                reserve = auto_reserve;
            } else {
                reserve = aimed_reserve;
            }
        }
        if (cost + reserve > unit->time_units
            && unit->time_units >= reserve) {
            step_result = RESULT_RESERVED + reserve_mode;
            return;
        }
        if (blocked == 0) {
            unit->time_units -= cost;
            unit->energy -= energy;
        }
    }
}
