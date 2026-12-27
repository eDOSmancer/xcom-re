#include "game.h"

/* Cell value while it is not yet set. */
#define CELL_UNSET 0xff
/* Values given to the cells are 1 to VALUE_MAX. */
#define VALUE_MAX 17
/* A value that is already used this many times is drawn again. */
#define USE_LIMIT 3
/* Draws for one cell before the last one is kept anyway. */
#define DRAW_LIMIT 250

/*
 * @00036ee0: give each cell of the geodata block that is still -1 a value
 * from 1 to VALUE_MAX, drawn with random_upto. A value already used
 * USE_LIMIT times is drawn again, up to DRAW_LIMIT draws; then the last
 * draw is kept. value_count counts the cells that have each value.
 */
void fill_unset_cells(void)
{
    short cells;
    short cell;
    short draws;
    short value;

    cells = geodata_block[0].width * geodata_block[0].height;
    for (cell = 0; cell < cells; cell++) {
        if (geodata_block[0].cell[cell] == CELL_UNSET) {
            for (draws = 0; draws < DRAW_LIMIT; draws++) {
                value = random_upto(VALUE_MAX) + 1;
                if (value_count[value] < USE_LIMIT) {
                    break;
                }
            }
            geodata_block[0].cell[cell] = value;
            value_count[value]++;
        }
    }
}
