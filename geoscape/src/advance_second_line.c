#include "game.h"

/*
 * @0003d000: advances the point of the second line stepper by the steps
 * of its line. The error term is reduced by the minor length on each step;
 * while it is above zero the point moves by the first pair of steps, when
 * it is not the error grows by the major length and the point moves by the
 * second pair. The walk ends after a step whose y step is 1. The steps
 * themselves are not changed.
 */
void advance_second_line(void)
{
    for (;;) {
        line2_error = line2_error - line2_minor2;
        if (line2_error > 0) {
            line2_x = line2_x + line2_step_x_hi;
            line2_y = line2_y + line2_step_y_hi;
            if (line2_step_y_hi == 1) {
                break;
            }
        } else {
            line2_error = line2_error + line2_major2;
            line2_x = line2_x + line2_step_x;
            line2_y = line2_y + line2_step_y;
            if (line2_step_y == 1) {
                break;
            }
        }
    }
}
