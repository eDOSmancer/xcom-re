#include "game.h"

#define PANEL_ROW_TOP 0x4a         /* row of the first line of numbers */
#define PANEL_ROW_MID 0x50         /* row of the second group */
#define PANEL_ROW_LOW 0x5e         /* row of the bottom line */
#define PANEL_WIDTH 320            /* bytes in a row of the shadow screen */
#define PANEL_BLOCK_COLS 31        /* columns of the block that is inverted */
#define PANEL_BLOCK_ROWS 13        /* rows of the block that is inverted */
#define PANEL_KEY 0x1f1            /* an inverted byte is PANEL_KEY - byte */

/*
 * @0002a4a0: draws the numbers and labels of the status panel into the
 * shadow screen, then inverts a block of 31 by 13 bytes. The block starts
 * at an offset that depends on time_scale. Nothing is returned.
 */
void draw_stats_panel(void)
{
    unsigned char *block = shadow_screen;
    unsigned short colour;
    unsigned short scale;
    short row;
    short col;
    short key;
    short v;

    colour = 0xf5;
    copy_picture_to_buffer((unsigned long *)geobord_picture);
    if (game_hour < 10) {
        print_decimal_at(game_hour, colour, PANEL_ROW_TOP, 0x10d, 0);
    } else {
        print_decimal_at(game_hour, colour, PANEL_ROW_TOP, 0x103, 0);
    }
    draw_text(clock_colon, colour, PANEL_ROW_TOP, 0x117, 0);
    if (minutes < 10) {
        draw_text(zero_digit, colour, PANEL_ROW_TOP, 0x11b, 0);
        print_decimal_at(minutes, colour, PANEL_ROW_TOP, 0x125, 0);
    } else {
        print_decimal_at(minutes, colour, PANEL_ROW_TOP, 0x11b, 0);
    }
    draw_text(clock_colon, colour, PANEL_ROW_TOP, 0x12f, 0);
    if (seconds < 10) {
        draw_text(zero_digit, colour, PANEL_ROW_MID, 0x133, 1);
        print_decimal_at(seconds, colour, PANEL_ROW_MID, 0x138, 1);
    } else {
        print_decimal_at(seconds, colour, PANEL_ROW_MID, 0x133, 1);
    }
    text_centre_x = 0x121;
    draw_text(game_text[186 + week_day], colour, 0x57, 0, 1);
    print_decimal_at(game_day, colour, PANEL_ROW_LOW, 0x10b, 1);
    if (game_day == 1 || game_day == 0x15 || game_day == 0x1f) {
        draw_text(game_text[171], colour, PANEL_ROW_LOW, -1, 1);
    } else if (game_day == 2 || game_day == 0x16) {
        draw_text(game_text[172], colour, PANEL_ROW_LOW, -1, 1);
    } else if (game_day == 3 || game_day == 0x17) {
        draw_text(game_text[173], colour, PANEL_ROW_LOW, -1, 1);
    } else {
        draw_text(game_text[174], colour, PANEL_ROW_LOW, -1, 1);
    }
    draw_text(game_text[month_text_index[game_month]], colour,
        PANEL_ROW_LOW, 0x127, 1);
    thousands_gap = 0;
    print_decimal_at((unsigned short)game_year, colour, 0x65, 0x117, 1);
    thousands_gap = 1;

    scale = time_scale;
    switch (scale) {
    case 1:
        block += 0x8d01;
        break;
    case 0xc:
        block += 0x8d21;
        break;
    case 0x3c:
        block += 0x9e81;
        break;
    case 0x168:
        block += 0x9ea1;
        break;
    case 0x2d0:
        block += 0xb001;
        break;
    case 0x4380:
        block += 0xb021;
        break;
    }
    key = PANEL_KEY;
    for (row = 0; row < PANEL_BLOCK_ROWS; row++) {
        for (col = 0; col < PANEL_BLOCK_COLS; col++) {
            *block = v = key - *block;
            block++;
        }
        block += PANEL_WIDTH - PANEL_BLOCK_COLS;
    }
}
