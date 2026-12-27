#include "game.h"

#define CELL_COUNT 10     /* eight neighbours, the cells below and above */
#define CELL_FIELDS 4    /* shorts of one record of neighbour_cells */

/*
 * @00028630: sort the records of neighbour_cells and their scores in
 * cell_scores, lowest score first: a bubble sort that walks both tables from
 * the end.
 */
void sort_neighbour_cells(void)
{
    short *rec;
    short *key;
    short step;
    short held;
    short pass;

    for (pass = 0; pass < CELL_COUNT - 1; pass++) {
        rec = &neighbour_cells[(CELL_COUNT - 2) * CELL_FIELDS];
        key = &cell_scores[CELL_COUNT - 2];
        for (step = 0; step < CELL_COUNT - 1; step++) {
            if (key[1] < key[0]) {
                held = rec[CELL_FIELDS];
                rec[CELL_FIELDS] = rec[0];
                rec[0] = held;
                held = rec[CELL_FIELDS + 1];
                rec[CELL_FIELDS + 1] = rec[1];
                rec[1] = held;
                held = rec[CELL_FIELDS + 2];
                rec[CELL_FIELDS + 2] = rec[2];
                rec[2] = held;
                held = rec[CELL_FIELDS + 3];
                rec[CELL_FIELDS + 3] = rec[3];    /* 3: the last field */
                rec[3] = held;
                held = key[1];
                key[1] = key[0];
                key[0] = held;
            }
            rec -= CELL_FIELDS;
            key--;
        }
    }
}
