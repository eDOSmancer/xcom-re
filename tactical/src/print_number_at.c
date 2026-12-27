#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define SCREEN_WIDTH 320  /* bytes per line of the screen */

/* the picking grid */
#define GRID_X 64
#define GRID_Y 64
#define GRID_ROWS 3
#define GRID_COLUMNS 8
#define CELL_STEP 24

/*
 * @00036900: draws value in colour at row y and column x of the screen, in
 * the way draw_number takes it (mode is passed on). The four bytes before
 * number_text are cleared first.
 */
void print_number_at(short value, unsigned char colour, short y, short x,
                     short mode)
{
    unsigned char *dst;

    dst = screen + y * SCREEN_WIDTH + x;
    prev_char_edges[0] = 0;
    prev_char_edges[1] = 0;
    prev_char_edges[2] = 0;
    prev_char_edges[3] = 0;
    draw_number(value, colour, dst, mode);
}


/*
 * @00036cd0: draw the picking grid (three rows of eight framed numbers from
 * base on), wait for a mouse button and return the number of the cell under
 * the mouse, or -1 when the click is outside the grid or not made with the
 * left button.
 */
short pick_grid_cell(short base)
{
    short value;
    short click_y;
    short x;
    short top;
    short y;
    short click_x;
    short k;
    short result;
    short row;
    short text_y;

    value = base;
    y = GRID_Y;
    x = GRID_X;
    click_y = 0;
    click_x = 0;
    for (row = 0, top = GRID_Y + 6; row < GRID_ROWS; row++) {
        for (k = 0, text_y = top; k < GRID_COLUMNS; k++) {
            draw_nested_frame(y, x, CELL_STEP - 1, CELL_STEP - 1, 2);
            print_number_at(value, 16, text_y, x + 2, 0);
            value++;
            x += CELL_STEP;
        }
        top += CELL_STEP;
        y += CELL_STEP;
        x = GRID_X;
    }
    draw_nested_frame(40, GRID_X, 23, 191, 1);
    text_centre_x = 160;
    if (base != 0) {
        draw_text(game_text[53], 16, 46, 83, 0);
    } else {
        draw_text(game_text[54], 16, 46, 83, 0);
    }
    result = -1;
    copy_to_screen(1);
    wait_and_set_counters();
    while (mouse_button == 0) {
        click_y = mouse_y;
        click_x = mouse_x;
    }
    if (mouse_button == 1
            && ((click_y > GRID_Y - 1)
                & (click_y < GRID_Y + GRID_ROWS * CELL_STEP))
            && ((click_x > GRID_X - 1)
                & (click_x < GRID_X + GRID_COLUMNS * CELL_STEP))) {
        result = GRID_COLUMNS * ((click_y - GRID_Y) / CELL_STEP)
                + (click_x - GRID_X) / CELL_STEP + base;
    }
    left_clicks_taken = take_counter(1);
    take_counter(2);
    left_clicks_taken = 0;
    right_clicks_taken = 0;
    return result;
}


/*
 * @00037060: draw the full-screen information panel: three lines of text
 * built in local buffers, a number, and the closing text (placed by the
 * language), then wait for the mouse. The first call also copies the
 * directory name and loads the title picture, as draw_title_panel does.
 */
void draw_info_panel(void)
{
    char first[0x3c];
    char second[0x3c];

    strcpy(first, game_text[56]);
    strcpy(second, game_text[57]);
    strcat(second, game_text[65 + active_side]);
    if (title_loaded == 0) {
        strcpy(data_dir, dir_arg);
        load_data_file(load_buffer, "ufograph/tac00.scr");
        title_loaded = 1;
    }
    draw_box(0, 0, 200, 320, 6);
    text_centre_x = 160;
    draw_text(game_text[58], 1, 68, 0, 0);
    text_centre_x = 160;
    draw_text(first, 1, 92, 0, 0);
    print_number_at(turn_number, 1, 92, 188, 0);
    text_centre_x = 160;
    draw_text(second, 1, 108, 0, 0);
    if (language == 1) {
        draw_text(game_text[59], 1, 132, 50, 0);
    } else {
        text_centre_x = 160;
        text_wrap_width = 280;
        draw_text(game_text[59], 1, 132, 0, 0);
    }
    copy_to_screen(1);
    while (mouse_button == 0) {
        ; /* VOID */
    }
    wait_and_set_counters();
}
