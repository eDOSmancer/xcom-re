#include "game.h"

#define GRID 6                  /* a base is 6 x 6 squares */
#define SQUARE 32               /* pixels of a square */
#define LINE_BYTES 320
#define LARGE_FACILITY 16       /* the hangar: 2 x 2 squares, kinds 16-19 */
#define MAP_WIDTH 192           /* the map is left of this column */

/*
 * @00018e40: screen on which facilities are built in base `base`. The list
 * of facilities that can be built (list_buildable_facilities) is shown first;
 * its button leaves the screen. After a pick, price, building time and upkeep
 * are shown beside the base map, the blinking outline of the facility follows
 * the mouse over the map, and the name of the facility under the pointer is
 * shown. A click on a free square next to a finished facility builds there
 * and takes the price, in thousands, from the funds; any other square gives
 * message 3, too little money message 6. A large facility needs four free
 * squares and may touch a finished facility on any side. Then the list is
 * shown again.
 *
 * Bugs of the original, kept here:
 * - `row` and `col` are set only while the pointer is on the map and below
 *   screen line 8, but a click there is refused only above line 8. A click
 *   exactly on line 8 uses the square of an earlier pass. If there was none
 *   since the screen was opened, both are unset: usually a message, but
 *   memory outside the base is read and could even be written.
 * - A large facility is accepted in the last column (col < GRID), where no
 *   outline is drawn: its right half lands in the first column, one row down.
 * - The neighbours are read before the test that they are on the map.
 *
 * Inferred from the registers: `i` is a counter and, further down, the flag
 * "may be built here".
 */
void run_facility_screen(short base)
{
    short width;
    short y;
    short cell;
    short height;
    short i;
    short blink;
    struct facility_rec *facility;
    short pressed;
    short first;
    short x;
    short row;
    short number_colour;
    short k;
    short colour;
    short left;
    unsigned char *p;
    struct base_rec *rec;
    short top;
    short col;
    short done;
    short mode;
    short running;

    width = 128;
    height = 160;
    top = 40;
    mode = 0;
    colour = 219;
    blink = 0;
    left = 192;
    number_colour = 209;
    first = 0;
    rec = &baselist[base];
    running = 1;
    while (running != 0) {
        run_list_screen(list_buildable_facilities, mode, first);
        mode = 1;
        first = list_first_row;
        wait_for_flag();
        if (picked_button != 0) {
            running = 0;
            continue;
        }
        facility = &facility_table[picked_item];
        load_background_picture(1);
        load_palette_set(7);
        draw_box(top, left, height, width, (unsigned char)colour);
        draw_text(game_text[facility_table[picked_item].text_index],
                     colour, top + 10, left + 10, 1);
        draw_text(game_text[73], colour, top + 22, left + 10, 1);
        draw_text("$", number_colour, top + 30, left + 10, 0);
        print_decimal(facility->cost * 1000, number_colour, text_x, 0);
        draw_text(game_text[74], colour, top + 50, left + 10, 1);
        print_decimal_at(facility->build_days, number_colour, top + 58,
                         left + 10, 0);
        draw_text(game_text[75], number_colour, 0, -1, 0);
        draw_text(game_text[76], colour, top + 78, left + 10, 1);
        draw_text("$", number_colour, top + 86, left + 10, 0);
        print_decimal(facility->upkeep * 1000, number_colour, text_x, 0);
        draw_button(top + height - 24, left + 8, 16, width - 16, colour,
                     game_text[72]);
        done = 0;
        copy_to_screen(1);
        wait_for_flag();
        while (done == 0) {
            p = shadow_screen;
            pressed = mouse_button;
            x = mouse_x;
            y = mouse_y;
            if (x < MAP_WIDTH) {
                draw_base_grid(base);
                /* clear the strip where the name of the facility goes */
                for (i = 0; i < 8; i++) {
                    for (k = 0; k < 120; k++, p++) {
                        *p = 0;
                    }
                    p += LINE_BYTES - 120;
                }
                if (x < MAP_WIDTH && y > 8) {
                    col = x / SQUARE;
                    row = (y - 8) / SQUARE;
                    cell = baselist[base].module[row][col];
                    if (cell != -1) {
                        if (cell > LARGE_FACILITY) {
                            cell = LARGE_FACILITY;
                        }
                        draw_text(
                            game_text[facility_table[cell].text_index],
                            214, 0, 0, 1);
                    }
                    if (blink != 0) {
                        p += row * SQUARE * LINE_BYTES + col * SQUARE;
                        if (picked_item < LARGE_FACILITY) {
                            for (k = 0; k < 31; k++, p++) {
                                p[0] = 16;
                                p[31 * LINE_BYTES] = 16;
                            }
                            for (k = 0; k < 32; k++, p += LINE_BYTES) {
                                p[0] = 16;
                                p[-31] = 16;
                            }
                        } else if (row < 5 && col < 5) {
                            for (k = 0; k < 63; k++, p++) {
                                p[0] = 16;
                                p[63 * LINE_BYTES] = 16;
                            }
                            for (k = 0; k < 64; k++, p += LINE_BYTES) {
                                p[0] = 16;
                                p[-63] = 16;
                            }
                        }
                    }
                    blink = 1 - blink;
                }
                copy_to_screen(1);
            } else if (blink != 0) {
                draw_base_grid(base);
                copy_to_screen(1);
            }
            if (pressed != 0) {
                done = poll_button_click();
                if (y < 8 || x >= MAP_WIDTH) {
                    row = -1;           /* line 8 itself is missed */
                }
                if (row != -1) {
                    done = 1;
                    if (facility->cost * 1000 <= funds) {
                        i = 0;
                        if (picked_item == LARGE_FACILITY) {
                            /* the four squares must be free and one of the
                             * eight squares around them a finished facility */
                            if (row < GRID && col < GRID
                                && rec->module[row][col] == -1
                                && rec->module[row][col + 1] == -1
                                && rec->module[row + 1][col] == -1
                                && rec->module[row + 1][col + 1] == -1) {
                                if (rec->module[row - 1][col] != -1 && row > 0
                                    && rec->days_left[row - 1][col] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row + 2][col] != -1 && row < 4
                                    && rec->days_left[row + 2][col] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row][col - 1] != -1 && col > 0
                                    && rec->days_left[row][col - 1] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row][col + 2] != -1 && col < 4
                                    && rec->days_left[row][col + 2] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row - 1][col + 1] != -1
                                    && row > 0
                                    && col < 5
                                    && rec->days_left[row - 1][col + 1] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row + 2][col + 1] != -1
                                    && row < 4
                                    && col < 5
                                    && rec->days_left[row + 2][col + 1] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row + 1][col - 1] != -1
                                    && col > 0
                                    && row < 5
                                    && rec->days_left[row + 1][col - 1] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row + 1][col + 2] != -1
                                    && col < 4
                                    && row < 5
                                    && rec->days_left[row + 1][col + 2] == 0) {
                                    i = 1;
                                }
                                if (i != 0) {
                                    rec->module[row][col] = picked_item;
                                    rec->days_left[row][col] =
                                        facility_table[picked_item].build_days;
                                    rec->module[row][col + 1] =
                                        picked_item + 1;
                                    rec->days_left[row][col + 1] =
                                        facility_table[picked_item].build_days;
                                    rec->module[row + 1][col] =
                                        picked_item + 2;
                                    rec->days_left[row + 1][col] =
                                        facility_table[picked_item].build_days;
                                    rec->module[row + 1][col + 1] =
                                        picked_item + 3;
                                    rec->days_left[row + 1][col + 1] =
                                        facility_table[picked_item].build_days;
                                }
                            }
                            if (i == 0) {
                                show_text_screen(3, 242);
                            }
                        } else {
                            if (rec->module[row][col] == -1) {
                                if (rec->module[row - 1][col] != -1 && row > 0
                                    && rec->days_left[row - 1][col] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row + 1][col] != -1 && row < 5
                                    && rec->days_left[row + 1][col] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row][col - 1] != -1 && col > 0
                                    && rec->days_left[row][col - 1] == 0) {
                                    i = 1;
                                }
                                if (rec->module[row][col + 1] != -1 && col < 5
                                    && rec->days_left[row][col + 1] == 0) {
                                    i = 1;
                                }
                                if (i != 0) {
                                    rec->module[row][col] = picked_item;
                                    rec->days_left[row][col] =
                                        facility_table[picked_item].build_days;
                                }
                            }
                            if (i == 0) {
                                show_text_screen(3, 242);
                            }
                        }
                        if (i != 0) {
                            funds -=
                                facility_table[picked_item].cost * 1000;
                            monthly_purchases[game_month] +=
                                facility_table[picked_item].cost;
                        }
                    } else {
                        show_text_screen(6, 242);
                    }
                }
            }
        }
        clear_screen(1);
        draw_base_map(base);
    }
}
