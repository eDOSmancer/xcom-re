#include "game.h"

/*
 * @0001abf0: margin of base `base`: its 96 project bytes are summed into
 * scientists_busy; then each square of the base holding facility 2 that is
 * built (days left 0) adds 50. The total is accumulated in lab_space
 * itself; returns the total less the sum.
 */
short base_margin(short base)
{
    short i;
    short col;

    lab_space = 0;
    scientists_busy = 0;
    for (i = 0; i < 96; i++) {
        scientists_busy += baseprojects[base].scientists[i];
    }
    for (i = 0; i < 6; i++) {
        for (col = 0; col < 6; col++) {
            if (baselist[base].module[i][col] == 2 &&
                baselist[base].days_left[i][col] == 0) {
                lab_space += 50;
            }
        }
    }
    return lab_space - scientists_busy;
}
