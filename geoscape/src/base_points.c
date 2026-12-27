#include "game.h"

/*
 * @0001baa0: add up the points of one base. Each production project of the
 * base that is still running (hours left not 0) adds its engineers and a
 * word of product_table to the sums; then each square of the base holding
 * facility 3 that is built (days left 0) adds 50. Stores the sums in
 * engineers_busy and workshop_used; the points of the squares are accumulated
 * in workshop_space itself. Returns those points less workshop_used.
 */
short base_points(short base)
{
    short i;
    short col;
    short eng;

    workshop_space = 0;
    workshop_used = 0;
    engineers_busy = 0;
    for (i = 0; i < 35; i++) {
        if (baseproduct[base].hours_left[i] != 0) {
            eng = baseproduct[base].engineers[i];
            workshop_used = workshop_used + eng;
            engineers_busy = engineers_busy + eng;
            workshop_used = workshop_used + product_table[i].work_space;
        }
    }
    for (i = 0; i < 6; i++) {
        for (col = 0; col < 6; col++) {
            if (baselist[base].module[i][col] == 3 &&
                baselist[base].days_left[i][col] == 0) {
                workshop_space += 50;
            }
        }
    }
    return workshop_space - workshop_used;
}
