#include "game.h"

#define TILE 32                 /* pixels of a square, and its picture */
#define GRID 6                  /* a base is 6 x 6 squares */
#define LINE_BYTES 320
#define FIRST_LINE 8            /* line of the shadow screen, first row */
#define CRAFT_COUNT 50
#define XCOM_KINDS 5            /* kinds below this one are own craft */
#define DAYS_COLOUR 214

/* Modules 16 to 19 are the four squares of the 2 x 2 facility. */
#define LARGE_FACILITY 16
#define LARGE_TOP_RIGHT (LARGE_FACILITY + 1)
#define LARGE_BOTTOM_LEFT (LARGE_FACILITY + 2)
#define LARGE_BOTTOM_RIGHT (LARGE_FACILITY + 3)

/* Pictures of basebits.pck. */
#define PIC_FLOOR 0
#define PIC_SMALL 1             /* finished small building, by size code */
#define PIC_SMALL_SITE 4        /* the same while it is being built */
#define PIC_PASSAGE_LEFT 7
#define PIC_PASSAGE_ABOVE 8
#define PIC_LARGE 9             /* finished 2 x 2 facility, by square */
#define PIC_LARGE_SITE 13       /* the same while it is being built */
#define PIC_MODULE 17           /* what stands in a small building */
#define PIC_CRAFT 33            /* craft in its hangar, by kind */
#define SPRITE(n) ((char *)basebits_pictures + basebits_table[n])

/* The craft is drawn 12 lines and 19 pixels into the hangar. */
#define CRAFT_ORIGIN ((FIRST_LINE + 12) * LINE_BYTES + 19)

/*
 * @000188d0: draw the map of base `base` into the shadow screen: the floor
 * of every square, the facility on it (or its building site with the days
 * that are left), the passages to finished neighbours on the left and above,
 * and the own craft of selected_base in the finished hangars. The hangars
 * are taken row by row, one for each craft.
 *
 * The square on the left or above is read before the test for the edge of
 * the map, so at an edge the original reads a byte outside the grid (the
 * result is not used then).
 *
 * Inferred, because only the registers show it: which picture addresses go
 * through `pic` and `offset`, and that `cell` counts the craft at the end.
 */
void draw_base_grid(short base)
{
    short row;
    short hangar_row;
    char *pic;
    struct unit_rec *craft;
    short col;
    short cell;
    short days;
    short hangar_col;
    short code;
    char *floor;
    unsigned short offset;

    shadow_cursor = shadow_screen + FIRST_LINE * LINE_BYTES;
    offset = basebits_table[PIC_FLOOR];
    floor = (char *)basebits_pictures + offset;
    for (row = 0; row < GRID; row++) {
        for (col = 0; col < GRID; col++) {
            draw_sprite(shadow_cursor, floor, TILE);
            cell = baselist[base].module[row][col];
            if (cell != -1) {
                days = baselist[base].days_left[row][col];
                if (cell >= LARGE_FACILITY) {
                    if (days != 0) {
                        pic = SPRITE(cell - (LARGE_FACILITY
                                              - PIC_LARGE_SITE));
                        draw_sprite(shadow_cursor, pic, TILE);
                        if (days != 0 && cell == LARGE_BOTTOM_RIGHT) {
                            print_decimal_at(days, DAYS_COLOUR,
                                    row * TILE, col * TILE - 11, 0);
                        }
                    } else {
                        draw_sprite(shadow_cursor,
                                    SPRITE(cell - (LARGE_FACILITY
                                                   - PIC_LARGE)),
                                    TILE);
                        if (cell == LARGE_FACILITY
                            || cell == LARGE_BOTTOM_LEFT) {
                            if (baselist[base].module[row][col - 1] != -1
                                && col > 0
                                && baselist[base].days_left[row][col - 1]
                                    == 0) {
                                draw_sprite(shadow_cursor - TILE / 2,
                                        SPRITE(PIC_PASSAGE_LEFT), TILE);
                            }
                        }
                        if (cell == LARGE_FACILITY
                            || cell == LARGE_TOP_RIGHT) {
                            if (baselist[base].module[row - 1][col] != -1
                                && row > 0
                                && baselist[base].days_left[row - 1][col]
                                    == 0) {
                                pic = SPRITE(PIC_PASSAGE_ABOVE);
                                draw_sprite(shadow_cursor
                                        - TILE / 2 * LINE_BYTES, pic, TILE);
                            }
                        }
                    }
                } else {
                    code = facility_table[cell].size_code;
                    if (baselist[base].days_left[row][col] != 0) {
                        offset = basebits_table[code + PIC_SMALL_SITE];
                        pic = basebits_pictures;
                        pic += offset;
                        draw_sprite(shadow_cursor, pic, TILE);
                    } else {
                        draw_sprite(shadow_cursor, SPRITE(code + PIC_SMALL),
                                TILE);
                        if (baselist[base].module[row][col - 1] != -1
                            && col > 0
                            && baselist[base].days_left[row][col - 1] == 0) {
                            draw_sprite(shadow_cursor - TILE / 2,
                                    SPRITE(PIC_PASSAGE_LEFT), TILE);
                        }
                        if (baselist[base].module[row - 1][col] != -1
                            && row > 0
                            && baselist[base].days_left[row - 1][col] == 0) {
                            draw_sprite(shadow_cursor - TILE / 2 * LINE_BYTES,
                                    SPRITE(PIC_PASSAGE_ABOVE), TILE);
                        }
                    }
                    cell += PIC_MODULE;
                    offset = basebits_table[cell];
                    draw_sprite(shadow_cursor,
                            (char *)basebits_pictures + offset, TILE);
                    if (days != 0) {
                        print_decimal_at(days, DAYS_COLOUR,
                                row * TILE + 16, 6 + col * TILE, 0);
                    }
                }
            }
            shadow_cursor += TILE;
        }
        shadow_cursor += TILE * LINE_BYTES - GRID * TILE;
    }
    hangar_row = 0;
    craft = craftlist;
    hangar_col = -1;
    for (cell = 0; cell < CRAFT_COUNT; cell++, craft++) {
        if (craft->kind != -1 && craft->kind < XCOM_KINDS
            && craft->is_at_base != 0 && craft->base_slot == selected_base) {
            while (hangar_row < GRID) {
                hangar_col++;
                if (hangar_col == GRID) {
                    hangar_row++;
                    hangar_col = 0;
                    if (hangar_row == GRID) {
                        break;
                    }
                }
                if (baselist[base].module[hangar_row][hangar_col]
                        == LARGE_FACILITY
                    && baselist[base].days_left[hangar_row][hangar_col] == 0) {
                    shadow_cursor = shadow_screen + CRAFT_ORIGIN
                            + hangar_col * TILE
                            + hangar_row * TILE * LINE_BYTES;
                    draw_sprite(shadow_cursor, SPRITE(craft->kind + PIC_CRAFT),
                            TILE);
                    break;
                }
            }
        }
    }
}
