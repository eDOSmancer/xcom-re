#include "game.h"

/*
 * @00033720: for each 24-byte record of route_records, look at the five
 * 3-byte cells from byte 4 on. A cell whose byte is 251 to 254 is passed
 * to join_route_points with its row and column.
 */
void flag_special_cells(void)
{
    short row;
    short col;
    unsigned char *rec;
    short value;

    rec = route_records;
    if (route_count > 0 && rect_entry_count > 0) {
        for (row = 0; row < route_count; row++) {
            for (col = 0; col < 5; col++) {
                value = rec[4 + col * 3];
                if (value < 0xff && value > 0xfa) {
                    join_route_points(row, col, value);
                }
            }
            rec += 0x18;
        }
    }
}
