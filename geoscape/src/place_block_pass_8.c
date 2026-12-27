#include "game.h"

/* Cell value while it is not set yet. */
#define CELL_UNSET 0xff
/* The three cells of a placed block other than its corner. */
#define CELL_COVERED 0xfe
/* Random positions tried for the block. */
#define PLACE_TRIES 20
/* The corner of a block gets CORNER_BASE to CORNER_BASE + CORNER_EXTRA. */
#define CORNER_BASE 12
#define CORNER_EXTRA 1
/* Unset cells left over get 0 to FILL_MAX. */
#define FILL_MAX 11

/*
 * @00037630: place one block of two by two cells at random
 * in the geodata grid. A position is used only when its four cells are all
 * unset; its first cell gets the corner value, the other three CELL_COVERED.
 * Then every cell that is still unset gets a random value.
 * The cell of column x and row y is number x * height + y.
 * Pass 8 of run_geodata_pass.
 */
void place_block_pass_8(void)
{
    short width = geodata_block[0].width;
    short height = geodata_block[0].height;
    short attempt;
    short x;
    short y;
    short is_free;
    short cell;
    short i;
    short j;

    for (attempt = 0; attempt < PLACE_TRIES; attempt++) {
        x = random_upto(width - 2);
        y = random_upto(height - 2);
        is_free = 1;
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (geodata_block[0].cell[j + ((x + i) * height + y)]
                        != CELL_UNSET) {
                    is_free = 0;
                }
            }
        }
        if (is_free != 0) {
            cell = y;
            cell += x * height;
            geodata_block[0].cell[cell++] =
                    random_upto(CORNER_EXTRA) + CORNER_BASE;
            geodata_block[0].cell[cell] = CELL_COVERED;
            cell += height - 1;
            geodata_block[0].cell[cell++] = CELL_COVERED;
            geodata_block[0].cell[cell] = CELL_COVERED;
            break;
        }
    }

    j = width * height;     /* number of cells */
    for (i = 0; i < j; i++) {
        if (geodata_block[0].cell[i] == CELL_UNSET) {
            geodata_block[0].cell[i] = random_upto(FILL_MAX);
        }
    }
}
