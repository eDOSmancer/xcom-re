#include "game.h"

#define PICTURE_LANGUAGE 1     /* picture drawn behind the menu */
#define PALETTE_SET 1          /* palette set loaded for the menu */
#define MENU_SHADE 0x86        /* shade of the menu buttons */
#define MENU_WIDTH 0xc0        /* width of the buttons, 192 columns */
#define MENU_HEIGHT 0x14       /* height of the buttons, 20 rows */
#define MENU_LEFT 0x40         /* left of the buttons */
#define FRAME_TOP 0x5a         /* top of the frame */

/*
 * @000161a0: shows the language menu with its three buttons, waits for a
 * click and stores the choice minus one in settings.language.
 */
void choose_language(void)
{
    short pick;

    load_background_picture(PICTURE_LANGUAGE);
    load_palette_set(PALETTE_SET);
    clear_screen(1);
    animate_box(FRAME_TOP, 0x90, 0x14, 0x20, 0x14, 0x20, 0xa0, 0x100, 0x14,
        MENU_SHADE);
    box_count = 0;
    draw_button(FRAME_TOP, MENU_LEFT, MENU_HEIGHT, MENU_WIDTH, MENU_SHADE,
        lang_name_english);
    draw_button(0x76, MENU_LEFT, MENU_HEIGHT, MENU_WIDTH, MENU_SHADE,
        lang_name_deutsche);
    draw_button(0x92, MENU_LEFT, MENU_HEIGHT, MENU_WIDTH, MENU_SHADE,
        lang_name_francais);
    copy_to_screen(1);
    wait_for_flag();
    do {
        pick = poll_button_click();
    } while (pick == 0);
    settings.language = pick - 1;
}
