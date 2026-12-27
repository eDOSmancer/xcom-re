#include "game.h"

/*
 * @00046b40: loads picture 10 and copies it to the buffer picture_buffer, then
 * draws the caption of the record: the number caption (from the table
 * chosen by the number) in the first colour, and the name caption from
 * game_text below it, in the second colour.
 */
void draw_caption(struct caption_rec *rec)
{
        short colour;
    short shade;

    colour = 0xf5;
    load_background_picture(10);
    shade = 0xf0;
    copy_picture_to_buffer(picture_buffer);
    if (rec->number > 99) {
        draw_text(game_text[299 + rec->number],
            (unsigned char)colour, 0x18, 5,
                     0);
        text_wrap_width = 300;
        draw_text(game_text[rec->text], (unsigned char)shade,
                     0x30, 10, 1);
    } else {
        draw_text(game_text[559 + rec->number],
            (unsigned char)colour, 0x18, 5,
                     0);
        text_wrap_width = 300;
        draw_text(game_text[rec->text], (unsigned char)shade,
                     0x30, 10, 1);
    }
}
