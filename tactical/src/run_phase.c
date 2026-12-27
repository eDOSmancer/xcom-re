#include "game.h"

/*
 * @00042fc0: run the routine of one phase, 1 to 8. Other values do nothing.
 */
void run_phase(short phase)
{
    if (phase == 1) {
        draw_phase_strips();
    }
    if (phase == 2) {
        draw_origin_cells();
    }
    if (phase == 3) {
        draw_phase_strips_down();
    }
    if (phase == 4) {
        draw_origin_cells_mirrored();
    }
    if (phase == 5) {
        draw_view_rows();
    }
    if (phase == 6) {
        draw_origin_cells_3();
    }
    if (phase == 7) {
        draw_phase_strips_up();
    }
    if (phase == 8) {
        draw_origin_cells_4();
    }
}
