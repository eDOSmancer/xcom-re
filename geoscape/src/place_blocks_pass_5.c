#include "game.h"

/*
 * @000370a0: lay out the cells for pass 5. Puts a column of cells 0, a row
 * of cells 1 or both at a random place that crosses no filled cell (cell 2
 * where they meet), then up to five 2 x 2 blocks on free cells (a random
 * value from 5 up and three cells 0xfe), and fills the cells that are still
 * 0xff from DAT_000653be.
 */
void place_blocks_pass_5(void)
{
    short col = -1;
    short width = geodata_block[0].width;
    short row = -1;
    short height = geodata_block[0].height;
    unsigned char *table = DAT_000653be;
    short moved;
    short is_free;
    int cell;
    short attempt;
    short block;
    short y;
    short x;
    short i;
    short j = 0;
    short v;

    if (random_upto(100) > 50) {
        col = random_upto(width - 3) + 1;
        if (random_upto(100) > 50) {
            row = random_upto(height - 3) + 1;
        }
    } else {
        row = random_upto(height - 2) + 1;
    }
    if (col != -1) {
        moved = 1;
        while (moved != 0) {
            moved = 0;
            for (i = 0; i < height; i++) {
                v = geodata_block[0].cell[col * height + i];
                if (v < 0xff && v > 1) {
                    moved = 1;
                    col++;
                    if (col == width) {
                        col = 0;
                    }
                    break;
                }
            }
        }
        for (i = 0; i < height; i++) {
            geodata_block[0].cell[col * height + i] = 0;
        }
    }
    if (row != -1) {
        is_free = 1;
        while (is_free != 0) {
            is_free = 0;
            for (i = 0; i < width; i++) {
                v = geodata_block[0].cell[i * height + row];
                if (v < 0xff && v > 1) {
                    is_free = 1;
                    row++;
                    if (row == height) {
                        row = 0;
                    }
                    break;
                }
            }
        }
        for (i = 0; i < width; i++) {
            geodata_block[0].cell[row + i * height] = 1;
        }
    }
    if (row != -1 && col != -1) {
        geodata_block[0].cell[col * height + row] = 2;
    }
    for (block = 0; block < 5; block++) {
        for (attempt = 0; attempt < 20; attempt++) {
            x = random_upto(width - 2);
            y = random_upto(height - 2);
            is_free = 1;
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    if (geodata_block[0].cell[(x + i) * height + y + j]
                            != 0xff) {
                        is_free = 0;
                    }
                }
            }
            if (is_free != 0) {
                i = x * height + y;
                geodata_block[0].cell[i] = random_upto(4) + 5;
                i++;
                cell = i;
                geodata_block[0].cell[cell] = 0xfe;
                i += height - 1;
                geodata_block[0].cell[i++] = 0xfe;
                geodata_block[0].cell[i] = 0xfe;
                break;
            }
        }
    }
    height *= width;
    for (i = 0; i < height; i++) {
        if (geodata_block[0].cell[i] == 0xff) {
            geodata_block[0].cell[i] = table[random_upto(15) + 10];
        }
    }
}
