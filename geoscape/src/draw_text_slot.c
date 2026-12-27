#include "game.h"

/* Colour of the timed texts. */
#define TEXT_COLOUR 0x5a

/* Added to the step of a slot to get the step of the text. */
#define STEP_BASE 0x55

/*
 * @000314b0: while a slot has a text (text_id is not 0), draws that text at
 * the origin of the slot and counts steps_left down. When it reaches 0 the
 * slot is freed by setting text_id to 0.
 */
void draw_text_slot(struct link_rec *link)
{
    short origin;

    if (link->text_id != 0) {
        origin = link->win_left + 4;
        draw_text(game_text[game_text_index[link->text_id]],
                     TEXT_COLOUR, link->win_top + STEP_BASE, origin, 1);
        link->text_steps_left--;
        if (link->text_steps_left == 0) {
            link->text_id = 0;
        }
    }
}
