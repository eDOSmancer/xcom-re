#include "game.h"

#define COLOUR_ROW 26       /* codes in one row of cell_colour_rows, */
#define COLOUR_CHOICES 9    /* and how many of them are used */
#define CELL_FREE 0xfc      /* a cell at or above this value is free */
#define GRID_WIDTH geodata_block[0].width
#define GRID_HEIGHT geodata_block[0].height

/*
 * @00036c10: place object id, whose colours come from row variant of
 * cell_colour_rows, on the grid at a random position where its w x h block
 * is free. Each cell gets a random colour of the row; the placement is
 * recorded in geodata_block[0].placed under the object's group.
 */
void place_on_grid(short id, short variant)
{
    short y;
    short x;
    unsigned char fits;
    short w;
    short x0;
    short colour;
    short y0;
    short h;

    w = object_shapes[id].width;
    h = object_shapes[id].height;
    fits = 0;
    while (fits == 0) {
        x0 = random_upto((unsigned short)(GRID_WIDTH - w));
        y0 = random_upto((unsigned short)(GRID_HEIGHT - h));
        fits = 1;
        for (x = x0; x < x0 + w; x++) {
            for (y = y0; y < y0 + h; y++) {
                if (geodata_block[0].cell[x * GRID_HEIGHT + y] < CELL_FREE) {
                    fits = 0;
                }
            }
        }
    }

    for (x = x0; x < x0 + w; x++) {
        for (y = y0; y < y0 + h; y++) {
            colour = ((unsigned char (*)[COLOUR_ROW])cell_colour_rows)
                [variant][random_upto(COLOUR_CHOICES)];
            geodata_block[0].cell[x * GRID_HEIGHT + y] = colour;
            geodata_block[0].flags[x * GRID_HEIGHT + y] = 0;
        }
    }

    geodata_block[0].placed[object_shapes[id].group].x10 = x0 * 10;
    geodata_block[0].placed[object_shapes[id].group].y10 = y0 * 10;
    geodata_block[0].placed[object_shapes[id].group].id = id;
    if (object_shapes[id].group != 0) {
        geodata_block[0].ufo_id = id;
    } else {
        geodata_block[0].craft_id = id;
    }
    geodata_block[0].placed_count++;
}
