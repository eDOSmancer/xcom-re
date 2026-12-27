#include <string.h>
#include "game.h"

/*
 * @000469f0: draws the label of an entry in two lines. The first line is
 * the text kind / 2 of the table kind_pair_text; for an odd kind the text of
 * game_text[449] is added at its end. The second line is the text named by
 * the entry's last field.
 */
void draw_two_line_label(struct entry_08 *entry)
{
    short small;
    short colour_second;
    short colour_first;
    char text[40];
    int kind;
    short half;
    short odd;

    colour_first = 0xf5;
    colour_second = 0xf0;
    kind = entry->kind;
    half = kind / 2;
    odd = kind % 2;
    small = settings.language != 0;
    strcpy(text, game_text[kind_pair_text[half]]);
    if (odd != 0) {
        strcat(text, game_text[449]);
    }
    if (settings.language == 0) {
        text_wrap_width = 0x99;
    } else {
        text_wrap_width = 0xa0;
    }
    draw_text(text, (unsigned char)colour_first, 0x18, 5, small);
    if (settings.language == 0) {
        text_wrap_width = 0x99;
    } else {
        text_wrap_width = 0xa0;
    }
    draw_text(game_text[entry->text_id],
        (unsigned char)colour_second, text_end_y, 5, 1);
}
