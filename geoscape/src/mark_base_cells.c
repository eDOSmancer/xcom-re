#include "game.h"

/*
 * Cell codes of the first grid of a base (module): -1 blocks a side, 0x10 to
 * 0x13 are special cells whose kinds are not known here. The original repeats
 * the relaxation pass 36 times; the reason is not known.
 */
#define GRID_SIDE 6
#define RELAX_PASSES 36

/*
 * @00021890: for base number `base`, mark the open sides of its 6x6 cells
 * in the flag arrays, from the two grids of its record. Starts from the
 * cells with code 0 and spreads to the neighbours, RELAX_PASSES times.
 * Inferred from the register allocation: the start value of `pass`, and that
 * the counters i and j change places between the first grid loop and the
 * relaxation.
 */
void mark_base_cells(short base)
{
    short i;
    short j;
    short pass = 0; /* start value inferred */
    struct base_rec *rec;

    rec = &baselist[base];
    for (j = 0; j < GRID_SIDE; j++) {
        for (i = 0; i < GRID_SIDE; i++) {
            if (rec->module[j][i] != 0) {
                access_lift_cells[j][i] = 0;
            } else {
                access_lift_cells[j][i] = 1;
            }
        }
    }
    for (pass = 0; pass < RELAX_PASSES; pass++) {
        for (i = 0; i < GRID_SIDE; i++) {
            for (j = 0; j < GRID_SIDE; j++) {
                if (!access_lift_cells[i][j]) {
                    continue;
                }
                if (rec->days_left[i][j] == 0) {
                    if (i + 1 < GRID_SIDE && rec->module[i + 1][j] != -1) {
                        access_lift_cells[i + 1][j] = 1;
                    }
                    if (i - 1 >= 0 && rec->module[i - 1][j] != -1) {
                        access_lift_cells[i - 1][j] = 1;
                    }
                    if (j + 1 < GRID_SIDE && rec->module[i][j + 1] != -1) {
                        access_lift_cells[i][j + 1] = 1;
                    }
                    if (j - 1 >= 0 && rec->module[i][j - 1] != -1) {
                        access_lift_cells[i][j - 1] = 1;
                    }
                    continue;
                }
                if (rec->module[i][j] < 0x10) {
                    continue;
                }
                if (rec->module[i][j] == 0x10) {
                    access_lift_cells[i][j + 1] = 1;
                    access_lift_cells[i + 1][j] = 1;
                    access_lift_cells[i + 1][j + 1] = 1;
                }
                if (rec->module[i][j] == 0x11) {
                    access_lift_cells[i][j - 1] = 1;
                    access_lift_cells[i + 1][j] = 1;
                    access_lift_cells[i + 1][j - 1] = 1;
                }
                if (rec->module[i][j] == 0x12) {
                    access_lift_cells[i][j + 1] = 1;
                    access_lift_cells[i - 1][j] = 1;
                    access_lift_cells[i - 1][j + 1] = 1;
                }
                if (rec->module[i][j] == 0x13) {
                    access_lift_cells[i][j - 1] = 1;
                    access_lift_cells[i - 1][j] = 1;
                    access_lift_cells[i - 1][j - 1] = 1;
                }
            }
        }
    }
}
