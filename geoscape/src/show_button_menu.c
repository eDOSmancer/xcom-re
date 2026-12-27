#include "game.h"

#define PALETTE_FIRST 0xe0     /* first colour of the palette range */
#define PALETTE_COUNT 0x10     /* colours in the range */
#define PICTURE_MENU 1         /* picture drawn behind the menu */
#define BOX_TOP 0xa
#define BOX_LEFT 0x20
#define BOX_WIDTH 0xb4         /* 180 columns */
#define BOX_HEIGHT 0x100       /* 256 rows */
#define BOX_COLOUR 0xf0
#define TEXT_WIDTH 0xa0        /* text_centre_x for the first line, 160 */
#define TEXT_COLOUR 0x8b
#define TEXT_ROW 0x21
#define TEXT_LEFT 0x28
#define BUTTON_SHADE 0x86
#define BUTTON_LEFT 0x30
#define BUTTON_HEIGHT 0xc      /* 12 rows */
#define BUTTON_WIDTH 0xe0      /* 224 columns */
#define BUTTON_FIRST_ROW 0x32  /* top of the first button */
#define BUTTON_STEP 0xd        /* rows from one button to the next */
#define BUTTON_BACK 10         /* value of the button that leaves the menu */

/*
 * @00045030: shows the menu box with its text line and ten buttons, then
 * waits for a pick. Every button but the last runs run_button_list.
 */
void show_button_menu(void)
{
    short shade = BUTTON_SHADE;
    short leave = 0;
    short button;

    load_background_picture(PICTURE_MENU);
    if (palette_set != 1) {
        palette_set = 1;
        set_palette_range(palette_sets[0].rgb, PALETTE_FIRST, PALETTE_COUNT);
    }
    animate_box(0x5a, 0x80, 0x14, 0x20, 0x14, 0x20, 0xa0, 0x100, 0x14, 0xf0);
    while (leave == 0) {
        draw_box(BOX_TOP, BOX_LEFT, BOX_WIDTH, BOX_HEIGHT, BOX_COLOUR);
        text_centre_x = TEXT_WIDTH;
        draw_text(game_text[402], TEXT_COLOUR, TEXT_ROW, TEXT_LEFT, 0);
        draw_button(BUTTON_FIRST_ROW, BUTTON_LEFT, BUTTON_HEIGHT,
            BUTTON_WIDTH, shade, game_text[403]);
        draw_button(BUTTON_FIRST_ROW + BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[404]);
        draw_button(BUTTON_FIRST_ROW + 2 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[405]);
        draw_button(BUTTON_FIRST_ROW + 3 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[406]);
        draw_button(BUTTON_FIRST_ROW + 4 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[407]);
        draw_button(BUTTON_FIRST_ROW + 5 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[408]);
        draw_button(BUTTON_FIRST_ROW + 6 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[409]);
        draw_button(BUTTON_FIRST_ROW + 7 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[410]);
        draw_button(BUTTON_FIRST_ROW + 8 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[411]);
        draw_button(BUTTON_FIRST_ROW + 9 * BUTTON_STEP, BUTTON_LEFT,
            BUTTON_HEIGHT, BUTTON_WIDTH, shade, game_text[77]);
        copy_to_screen(1);
        do {
            button = poll_button_click();
        } while (button == 0);
        if (button == BUTTON_BACK) {
            leave = 1;
        } else {
            run_button_list(button - 1);
        }
    }
}


/*
 * @00045280: runs the list callback list_info_entries from button `arg`, and
 * repeats until the list sets picked_button to 1. Each pass that is not
 * the last also calls show_info_entry with the pick.
 */
void run_button_list(short arg)
{
    short again = 1;

    while (again != 0) {
        run_list_screen(list_info_entries, arg, 0);
        if (picked_button == 1) {
            again = 0;
        } else {
            show_info_entry(picked_item);
        }
        init_counters();
    }
}
