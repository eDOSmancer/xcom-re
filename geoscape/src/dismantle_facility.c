#include "game.h"

#define GRID_SIDE 6
#define NO_MODULE (-1)

/* Values of base_rec.module; the last four are the squares of a hangar. */
#define MODULE_ACCESS_LIFT 0
#define MODULE_QUARTERS 1       /* room for 50 people */
#define MODULE_LAB 2            /* room for 50 scientists */
#define MODULE_WORKSHOP 3       /* room for 50 points of production */
#define MODULE_STORES 7
#define MODULE_ALIEN_CELLS 8
#define MODULE_PSI_LAB 14
#define HANGAR 16

#define PEOPLE_ROOM 50
#define STORES_ROOM 500
#define ALIEN_RECORDS 50
#define SOLDIERS 250

/* The box with the question. */
#define COLOUR_TEXT 219
#define COLOUR_BUTTON 247
#define COLOUR_BOX 242

/*
 * @00021120: the player wants to dismantle the facility on the square
 * (row, col) of the base shown_base. It cannot go while it is in use, nor
 * when other squares would lose their way to the access lift; to test that,
 * it is taken out of the grid for a moment, a hangar with all its four
 * squares. The lift itself can only go last. Refused: a message, one text
 * when it is in use, another when it holds the base together. Otherwise a
 * box with two buttons, and the facility goes when the first is clicked.
 * With the access lift the whole base is given up.
 */
void dismantle_facility(short row, short col)
{
    short width;
    short code_3;
    short row_1;
    short col_1;
    short in_use;
    short height;
    short code_2;
    short row_3;
    short blocked;
    short button;
    short i;
    short module;
    short colour;
    short code_1;
    short j;
    struct base_rec *rec;
    short row_2;
    short left;
    short col_3;
    short top;
    short col_2;

    rec = &baselist[shown_base];
    blocked = 0;
    in_use = 0;
    button = 0;
    top = 60;
    left = 20;
    height = 80;
    width = 152;
    colour = COLOUR_BOX;
    module = rec->module[row][col];
    if (module == MODULE_ACCESS_LIFT) {
        for (i = 0; i < GRID_SIDE; i++) {
            for (j = 0; j < GRID_SIDE; j++) {
                if (rec->module[i][j] > MODULE_ACCESS_LIFT) {
                    blocked = 1;
                    in_use = 1;
                    break;
                }
            }
        }
    } else {
        if (rec->days_left[row][col] == 0) {
            if (module == MODULE_QUARTERS) {
                if (base_totals(selected_base) < PEOPLE_ROOM) {
                    blocked = 1;
                    in_use = 1;
                }
            }
            if (module == MODULE_LAB) {
                if (base_margin(shown_base) < PEOPLE_ROOM) {
                    blocked = 1;
                    in_use = 1;
                }
            }
            if (module == MODULE_WORKSHOP) {
                if (base_points(shown_base) < PEOPLE_ROOM) {
                    blocked = 1;
                    in_use = 1;
                }
            }
            if (module == MODULE_STORES) {
                if (base_score(selected_base) < STORES_ROOM) {
                    blocked = 1;
                    in_use = 1;
                }
            }
            if (module == MODULE_ALIEN_CELLS) {
                for (i = 0; i < ALIEN_RECORDS; i++) {
                    if (alienstore[i].first != 0
                        && alienstore[i].base == selected_base) {
                        blocked = 1;
                        in_use = 1;
                        break;
                    }
                }
            }
            if (module == MODULE_PSI_LAB) {
                for (i = 0; i < SOLDIERS; i++) {
                    if (soldierlist[i].rank != -1
                        && soldierlist[i].base == selected_base
                        && soldierlist[i].in_psi_lab != 0) {
                        blocked = 1;
                        in_use = 1;
                        break;
                    }
                }
            }
            if (module >= HANGAR) {
                if (count_free_hangars(selected_base) == 0) {
                    blocked = 1;
                    in_use = 1;
                }
            }
        }
        rec->module[row][col] = NO_MODULE;
        if (module >= HANGAR) {
            if (module == HANGAR) {
                row_1 = row;
                col_1 = col + 1;
                row_2 = row + 1;
                col_2 = col;
                row_3 = row_2;
                col_3 = col_1;
            }
            if (module == HANGAR + 1) {
                row_1 = row;
                col_1 = col - 1;
                row_2 = row + 1;
                col_2 = col;
                row_3 = row_2;
                col_3 = col_1;
            }
            if (module == HANGAR + 2) {
                row_1 = row;
                col_1 = col + 1;
                row_2 = row - 1;
                col_2 = col;
                row_3 = row_2;
                col_3 = col_1;
            }
            if (module == HANGAR + 3) {
                row_1 = row;
                col_1 = col - 1;
                row_2 = row - 1;
                col_2 = col;
                row_3 = row_2;
                col_3 = col_1;
            }
            code_1 = rec->module[row_1][col_1];
            rec->module[row_1][col_1] = NO_MODULE;
            code_2 = rec->module[row_2][col_2];
            rec->module[row_2][col_2] = NO_MODULE;
            code_3 = rec->module[row_3][col_3];
            rec->module[row_3][col_3] = NO_MODULE;
        }
        mark_base_cells(shown_base);
        for (i = 0; i < GRID_SIDE; i++) {
            for (j = 0; j < GRID_SIDE; j++) {
                if (rec->module[i][j] != NO_MODULE
                    && access_lift_cells[i][j] == 0) {
                    blocked = 1;
                    break;
                }
            }
            if (blocked != 0) {
                break;
            }
        }
        rec->module[row][col] = module;
        if (module >= HANGAR) {
            rec->module[row_1][col_1] = code_1;
            rec->module[row_2][col_2] = code_2;
            rec->module[row_3][col_3] = code_3;
        }
    }
    if (blocked == 0) {
        wait_for_flag();
        load_background_picture(13);
        load_palette_set(7);
        draw_box(top, left, height, width, colour);
        text_centre_x = 96;
        draw_text(game_text[849], COLOUR_TEXT, top + 15, left + 40, 1);
        text_centre_x = 96;
        if (module >= HANGAR) {
            draw_text(game_text[facility_table[HANGAR].text_index],
                COLOUR_TEXT, top + 25, left + 40, 1);
        } else {
            draw_text(game_text[facility_table[module].text_index],
                COLOUR_TEXT, top + 25, left + 40, 1);
        }
        box_count = 0;
        draw_button(top + height - 25, left + 16, 16, width / 2 - 32,
            COLOUR_BUTTON, game_text[77]);
        draw_button(top + height - 25, left + width / 2 + 16, 16,
            width / 2 - 32, COLOUR_BUTTON, game_text[50]);
        copy_to_screen(1);
        while (button == 0) {
            button = poll_button_click();
        }
        if (button == 1) {
            rec->module[row][col] = NO_MODULE;
            if (module >= HANGAR) {
                rec->module[row_1][col_1] = NO_MODULE;
                rec->module[row_2][col_2] = NO_MODULE;
                rec->module[row_3][col_3] = NO_MODULE;
            }
            if (module == MODULE_ACCESS_LIFT) {
                baselist[shown_base].name[0] = 0;
                baselist[shown_base].unused = 1;
                location[selected_base].kind = 0;
            }
        }
    } else {
        load_background_picture(13);
        load_palette_set(7);
        if (in_use != 0) {
            show_text_screen(12, COLOUR_BOX);
        } else {
            show_text_screen(13, COLOUR_BOX);
        }
    }
}
