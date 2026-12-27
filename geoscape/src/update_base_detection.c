#include "game.h"

/*
 * @00021040: work out the detection values of one base from its 6 x 6
 * squares. Only squares with no days left to build count: a square with
 * facility type 4 gives 10, type 5 gives 20 (both counted in detection[0]),
 * and type 15 gives 100 in detection[2].
 */
void update_base_detection(short base)
{
    short has_type15 = 0;
    struct base_rec *b = baselist + base;
    short row;
    short has_type5 = 0;
    short col;
    short has_type4 = 0;

    for (row = 0; row < 6; row++) {
        for (col = 0; col < 6; col++) {
            if (b->days_left[row][col] == 0) {
                if (b->module[row][col] == 4) {
                    has_type4 = 1;
                }
                if (b->module[row][col] == 5) {
                    has_type5 = 2;
                }
                if (b->module[row][col] == 15) {
                    has_type15 = 1;
                }
            }
        }
    }
    b->detection[0] = has_type4 * 10 + has_type5 * 10;
    b->detection[1] = has_type5 * 10;
    b->detection[2] = has_type15 * 100;
}
