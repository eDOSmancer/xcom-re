#include "game.h"

/*
 * @00046c20: draws the two text lines of an entry. Each line is wrapped at
 * the width of the entry's kind (kind_wrap_width); the first line takes its
 * text from kind_text_id, the second from the text id in text_id. The second
 * line is drawn below the first one, in the colour 0xf0, with the step that
 * the first call left in text_end_y.
 */
void draw_entry_lines(struct entry_08 *entry)
{
    short colour = 0xf5;
    short second_colour = 0xf0;

    text_wrap_width = kind_wrap_width[entry->kind];
    draw_text(game_text[kind_text_id[entry->kind]],
                 (unsigned char)colour, 0x18, 5, 0);
    text_wrap_width = kind_wrap_width[entry->kind];
    draw_text(game_text[entry->text_id],
                 (unsigned char)second_colour, text_end_y, 5, 1);
}
