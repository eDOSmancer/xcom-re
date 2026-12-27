#include "game.h"

#define SCREEN_WIDTH 320
#define BOX_ROWS 11
#define BOX_COLS 15
#define BOX_TOP_OFFSET 0xa12c
#define NUMBER_COLOUR 16
#define BORDER_COLOUR 15

/*
 * @00036a20: animates the fill colour of the boxes and draws their numbers.
 * number_box_count boxes are drawn, at most 10, each one 12 rows above the
 * last. The number of two digits is drawn 2 pixels further left.
 */
void draw_number_boxes(void)
{
    short label_y;
    short index;
    short row;
    short col;
    short label_x;
    unsigned char *cell;

    box_fill_colour += box_fill_step;
    if (box_fill_colour == 44) {
        box_fill_step = -2;
    }
    if (box_fill_colour == 32) {
        box_fill_step = 1;
    }
    if (number_box_count != 0) {
        if (number_box_count > 10) {
            number_box_count = 10;
        }
        cell = screen + BOX_TOP_OFFSET;
        for (index = 0; index < number_box_count; index++) {
            for (row = 0; row < BOX_ROWS; row++) {
                for (col = 0; col < BOX_COLS; col++) {
                    if (row == 0 || row == 10 || col == 0 || col == 14) {
                        *cell = BORDER_COLOUR;
                    } else {
                        *cell = box_fill_colour;
                    }
                    cell++;
                }
                cell += SCREEN_WIDTH - BOX_COLS;
            }
            if (index == 9) {
                label_x = 304;
            } else {
                label_x = 306;
            }
            label_y = 131 - index * 12;
            cell -= 23 * SCREEN_WIDTH;
            draw_small_number(index + 1, NUMBER_COLOUR,
                label_x + (label_y * SCREEN_WIDTH + screen));
        }
    }
}
