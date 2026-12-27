#include "game.h"

/* Cell value while it is not set yet. */
#define CELL_UNSET 0xff
/* The three cells of a placed block other than its corner. */
#define CELL_COVERED 0xfe
/* Blocks placed by one call, if there is room. */
#define BLOCK_COUNT 2
/* Random positions tried for each block. */
#define PLACE_TRIES 20
/* The corner of a block gets CORNER_BASE to CORNER_BASE + CORNER_EXTRA. */
#define CORNER_BASE 10
#define CORNER_EXTRA 1
/* Unset cells left over get FILL_BASE to FILL_BASE + FILL_MAX. */
#define FILL_BASE 2
#define FILL_MAX 7

/*
 * @00036f50: place up to BLOCK_COUNT blocks of two by two cells at random
 * in the geodata grid. A position is used only when its four cells are all
 * unset; its first cell gets the corner value, the other three CELL_COVERED.
 * Then every cell that is still unset gets a random value.
 * The cell of column x and row y is number x * height + y.
 * Pass 2 of run_geodata_pass.
 */
void place_blocks_pass_2(void)
{
    short width = geodata_block[0].width;
    short height = geodata_block[0].height;
    short attempt;
    short block;
    short x;
    short is_free;
    short y;
    short i;
    short j;

    for (block = 0; block < BLOCK_COUNT; block++) {
        for (attempt = 0; attempt < PLACE_TRIES; attempt++) {
            x = random_upto(width - 2);
            y = random_upto(height - 2);
            is_free = 1;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    if (geodata_block[0].cell[(x + i) * height + y + j]
                            != CELL_UNSET) {
                        is_free = 0;
                    }
                }
            }
            if (is_free != 0) {
                /* from here on i is a cell number */
                i = y + x * height;
                geodata_block[0].cell[i++] =
                        random_upto(CORNER_EXTRA) + CORNER_BASE;
                geodata_block[0].cell[i] = CELL_COVERED;
                i += height - 1;
                geodata_block[0].cell[i++] = CELL_COVERED;
                geodata_block[0].cell[i] = CELL_COVERED;
                break;
            }
        }
    }

    j = width * height;     /* number of cells */
    for (i = 0; i < j; i++) {
        if (geodata_block[0].cell[i] == CELL_UNSET) {
            geodata_block[0].cell[i] = random_upto(FILL_MAX) + FILL_BASE;
        }
    }
}
