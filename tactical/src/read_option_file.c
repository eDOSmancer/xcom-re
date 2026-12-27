#include <stdio.h>
#include "game.h"

/*
 * @0002fa50: read the six option words from missdat/option.dat. If the file
 * holds all twelve bytes, copy them to the option variables; the file is
 * closed in either case.
 */
void read_option_file(void)
{
    FILE *f;

    f = fopen("missdat/option.dat", "rb");
    if (f != NULL) {
        if (fread(option_words, 1, 12, f) == 12) {
            scroll_speed = option_words[0];
            move_speed = option_words[1];
            xcom_move_speed = option_words[2];
            alien_move_speed = option_words[3];
            fire_speed = option_words[4];
            scroll_type = option_words[5];
        }
        fclose(f);
    }
}
