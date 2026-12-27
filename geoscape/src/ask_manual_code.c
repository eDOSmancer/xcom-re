#include "game.h"

#define CODE_DIGITS 8       /* digits the player has to type */
#define CODE_ROW 12         /* bytes for each code in the table */
#define CODE_SIZE 20
#define INPUT_LENGTH 15
#define MAX_ATTEMPTS 3
#define LAST_CODE 49
#define WHITE 240

/*
 * @00016550: ask for a code from the manual. The player sees the page to look
 * at, 13 + 2 * r, and types its eight digits; they are compared with row r of
 * the table at manual_codes. Characters that are no digits are skipped. After
 * three wrong answers the game ends.
 */
void ask_manual_code(void)
{
    int ok;
    int r;
    char code[CODE_SIZE] = "";
    int pos;
    int i;
    int end;
    int page;
    int c;
    int attempts;
    int digits;

    attempts = 0;
    r = random_upto(LAST_CODE - 1) + 1;
    page = 2 * r + 13;
    while (attempts < MAX_ATTEMPTS && settings.first_start != 0) {
        attempts++;
        draw_box(0, 0, 200, 320, 0x86);
        text_centre_x = 160;
        draw_text(game_text[780], WHITE, 24, 0, 0);
        text_centre_x = 160;
        text_wrap_width = 304;
        draw_text(game_text[966], WHITE, 60, 0, 1);
        text_x += 8;
        print_decimal(page, WHITE, text_x, 1);
        if (settings.language == 1) {
            draw_text(" ein.", WHITE, 80, -1, 1);
        }
        copy_to_screen(1);
        read_text_input(code, 100, 120, INPUT_LENGTH, 139, 0);
        ok = 1;
        digits = 0;
        pos = CODE_ROW * r;
        end = pos + CODE_DIGITS;
        for (i = 0; i < INPUT_LENGTH; i++) {
            c = code[i];
            if (c >= '0' && c <= '9') {
                if (c != manual_codes[pos]) {
                    ok = 0;
                }
                pos++;
                digits++;
            }
            if (pos == end || ok == 0) {
                break;
            }
        }
        if (ok != 0 && digits == CODE_DIGITS) {
            settings.first_start = 0;
        }
        code[0] = 0;
    }
    if (settings.first_start != 0) {
        main_loop_done = 1;
        quit_flag = 1;
        start_mode = 0;
    }
}
