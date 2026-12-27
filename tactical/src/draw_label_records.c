#include "game.h"

#define LABEL_COUNT 8
#define LABEL_COLOUR 0x40

/*
 * @000301a0: draw up to LABEL_COUNT labels. A label is 3 bytes: y / 8 (byte
 * 0), x / 16 (byte 1) and an index of the text (byte 2). A label whose y is 0
 * is skipped without advancing the pointer, so the list ends there in effect.
 */
void draw_label_records(unsigned char *rec)
{
    unsigned char y;
    unsigned short x;
    unsigned char text;
    short i;

    for (i = 0; i < LABEL_COUNT; i++) {
        if (*rec != 0) {
            y = *rec++ << 3;
            x = *rec++ << 4;
            text = *rec++;
            draw_text(game_text[label_text_index[text]], LABEL_COLOUR, y, x,
                         1);
        }
    }
}
