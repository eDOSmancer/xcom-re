#include <conio.h>
#include <io.h>
#include <stdio.h>
#include <string.h>

#include "game.h"

/* The original expands strcpy and strcat in place. */
#pragma intrinsic(strcpy, strcat)

#define RECORD_BYTES 24     /* sizeof(struct spawn_point) */
#define MAX_FILE_BYTES 64000    /* bytes of a full screen, the buffer */
#define NO_LINK 0xfb            /* from here on a link is no record */
#define MAX_RECORDS 250
#define ROUTE_POINTS ((struct spawn_point *)route_records)

/*
 * @00032fe0: load the map called name into the grid at (x, y, z): the cells
 * come from "maps/NAME.map" (three size bytes, then 4 bytes per cell, each
 * byte above 1 raised by shift). When routes is not zero the records of
 * "routes/NAME.rmp" are appended to the record and entry tables. Returns 1,
 * or 0 when a file is missing or the map does not fit.
 */
short load_map_block(char *name, short y, short x, short z,
               unsigned char shift, short routes)
{
    short i;
    FILE *file;
    short level;
    unsigned char *p;
    short m;
    short count;
    short ysize;
    short zsize;
    FILE *route_file;
    char map_path[36];
    unsigned short length;
    char route_path[36];
    short k;
    short xsize;
    unsigned char *q;
    short j;

    strcpy(map_path, dir_arg);
    strcat(map_path, "maps/");
    strcpy(route_path, dir_arg);
    strcat(route_path, "routes/");
    strcat(map_path, name);
    z--;
    strcat(map_path, ".map");
    strcat(route_path, name);
    strcat(route_path, ".rmp");
    file = fopen(map_path, "rb");
    if (file == NULL) {
        printf("cannot open ");
        printf(map_path);
        getch();
        return 0;
    }
    length = filelength(fileno(file));
    if (length < MAX_FILE_BYTES) {
        if (fread(screen, 1, length, file) != length) {
            printf("couldnt read ");
            printf(map_path);
            getch();
        }
    }
    fclose(file);
    p = screen;
    ysize = *p++;
    xsize = *p++;
    zsize = *p++;
    if (y + ysize > grid_height) {
        printf("\ncouldn't fit Y axis");
        getch();
        return 0;
    }
    if (x + xsize > grid_width) {
        printf("\ncouldn't fit X axis");
        getch();
        return 0;
    }
    if (grid_levels - zsize < 0) {
        printf("\ncouldn't fit Z axis");
        getch();
        return 0;
    }
    z = z - (zsize - 1);
    for (level = 0; level < zsize; level++) {
        q = (unsigned char *)&map[z * level_cells + y * grid_width + x];
        for (i = 0; i < ysize; i++) {
            for (j = 0; j < xsize; j++) {
                if (*p > 1) {
                    for (m = 0; m < 4; q++, m++, p++) {
                        if (*p > 1) {
                            *q = *p + shift;
                        } else if (m == 3) {
                            *q = 0;
                        }
                    }
                } else {
                    for (k = 0; k < 4; q++, k++, p++) {
                        if (*p > 1) {
                            *q = *p + shift;
                        }
                    }
                }
            }
            q += 4 * (grid_width - xsize);
        }
        z += 1;
    }
    if (routes != 0) {
        route_file = fopen(route_path, "rb");
        if (route_file == NULL) {
            printf("\ncannot open ");
            printf(route_path);
            getch();
        } else {
            last_file_size = filelength(fileno(route_file));
            if (last_file_size / sizeof(struct spawn_point) + route_count
                        < MAX_RECORDS
                && fread(route_records + route_count * RECORD_BYTES, 1,
                         last_file_size, route_file) == last_file_size) {
                block_bounds[rect_entry_count * 4] = y;
                block_bounds[rect_entry_count * 4 + 1] = x;
                block_bounds[rect_entry_count * 4 + 2] = y + ysize - 1;
                block_bounds[rect_entry_count * 4 + 3] = x + xsize - 1;
                count = last_file_size / sizeof(struct spawn_point);
                for (j = route_count; j < route_count + count; j++) {
                    ROUTE_POINTS[j].block = rect_entry_count;
                    ROUTE_POINTS[j].y += y;
                    ROUTE_POINTS[j].x += x;
                    ROUTE_POINTS[j].level += grid_levels - zsize;
                    for (level = 0; level < 5; level++) {
                        if (ROUTE_POINTS[j].links[level][0] < NO_LINK) {
                            ROUTE_POINTS[j].links[level][0] += route_count;
                        }
                    }
                }
                route_count += count;
                rect_entry_count++;
            }
            fclose(route_file);
        }
    }
    return 1;
}
