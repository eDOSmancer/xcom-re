#include "game.h"

#define BOX_TOP 0x1e           /* top of the box */
#define BOX_LEFT 0x30          /* left of the box */
#define BOX_WIDTH 0x8c         /* 140 columns */
#define BOX_HEIGHT 0xe0        /* 224 rows */
#define BOX_COLOUR 0xf0        /* colour of the box and of the question */
#define TEXT_WIDTH 0xa0        /* text_centre_x for the question, 160 */
#define QUESTION_ROW 0x58      /* row of the question line */
#define BUTTON_ROW 0x92        /* top of both buttons */
#define BUTTON_HEIGHT 0xe      /* height of a button, 14 rows */
#define BUTTON_WIDTH 0x50      /* width of a button, 80 columns */
#define BUTTON_SHADE 0x86      /* shade of the buttons */
#define BUTTON_LEFT_1 0x40     /* left of the first button */
#define BUTTON_LEFT_2 0xb0     /* left of the second button */
#define PICTURE_BOX 5          /* picture drawn behind the box */
#define BUTTON_SECOND 2        /* value of the second button */

/*
 * @0002e750: shows a box with two buttons and waits for a click. Returns 2
 * when the second button was picked, and 1 otherwise.
 */
short two_button_box(void)
{
    short button;

    load_palette_set(1);
    load_background_picture(PICTURE_BOX);
    draw_box(BOX_TOP, BOX_LEFT, BOX_WIDTH, BOX_HEIGHT, BOX_COLOUR);
    text_centre_x = TEXT_WIDTH;
    draw_text(game_text[182], BOX_COLOUR, QUESTION_ROW, 0, 0);
    draw_button(BUTTON_ROW, BUTTON_LEFT_1, BUTTON_HEIGHT, BUTTON_WIDTH,
        BUTTON_SHADE, game_text[77]);
    draw_button(BUTTON_ROW, BUTTON_LEFT_2, BUTTON_HEIGHT, BUTTON_WIDTH,
        BUTTON_SHADE, game_text[183]);
    copy_to_screen(1);
    do {
        button = poll_button_click();
    } while (button == 0);
    init_counters();
    wait_for_flag();
    return (button == BUTTON_SECOND) + 1;
}
