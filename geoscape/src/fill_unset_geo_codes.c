#include "game.h"

/*
 * @00036e90: give every cell of the geodata grid that is still unset a code
 * from a table. The table entry is chosen by random_upto, which is asked for
 * a number up to 15.
 */
void fill_unset_geo_codes(void)
{
    short count;
    short i;
    unsigned char *choice;

    count = geodata_block[0].width * geodata_block[0].height;
    for (i = 0; i < count; i++) {
        /* 0xff: the cell has no code yet */
        if (geodata_block[0].cell[i] == 0xff) {
            choice = cell_colour_rows + random_upto(15);
            /* 10: the codes start at the tenth byte of the table */
            geodata_block[0].cell[i] = choice[10];
        }
    }
}
