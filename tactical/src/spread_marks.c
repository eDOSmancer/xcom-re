#include "game.h"

#define MARK_COUNT      400     /* records in cell_marks */
#define MARK_ACTIVE     2       /* state of an entry that is spreading */
#define MARK_PENDING    3       /* the other state that is handled here */
#define LEVEL_MAX       15      /* largest value of count_03 */

/*
 * @00043c60: for each entry of cell_marks that is in state 2 or 3 and whose
 * counter (step_05) is zero: take one off its level (count_03). At zero
 * the entry is finished and its bit in smoke_bitmap is cleared. Otherwise the
 * entry spreads to the four neighbouring cells (y + 1, y - 1, x + 1, x - 1)
 * that are inside the grid and not shut off by a wall with block_smoke: the
 * neighbour's entry (find_or_free_mark) gets the level added (limits 0 to 15),
 * a random value 0 to 2 in frame_offset, and its bit is set in smoke_bitmap.
 */
void spread_marks(void)
{
    unsigned char *cell;
    short i;
    unsigned char y;
    short byte_no;
    int idx;
    struct mcd_rec *kind;
    short n;
    unsigned char x;
    struct cell_mark *rec;
    struct cell_mark *mark;
    unsigned char mask;

    rec = cell_marks;
    for (i = 0; i < MARK_COUNT; i++, rec++) {
        if (rec->blast_kind != MARK_ACTIVE
                && rec->blast_kind != MARK_PENDING) {
            continue;
        }
        if (rec->step_05 != 0) {
            continue;
        }
        y = rec->y_00;
        x = rec->x_01;
        rec->count_03--;
        if (rec->count_03 != 0) {
            if (y + 1 < grid_height) {
                cell = cell_address(x, y + 1, rec->z_02);
                if (cell[2] == 0
                        || (kind = &mcd_records[cell[2]])->block_smoke == 0) {
                    mark = find_or_free_mark(x, y + 1, rec->z_02);
                    if (mark != NULL
                        && (mark->blast_kind == 0
                            || (mark->blast_kind == MARK_ACTIVE
                                && mark->step_05 != 0))) {
                        if (mark->blast_kind == 0) {
                            mark->count_03 = 0;
                        }
                        mark->blast_kind = MARK_ACTIVE;
                        mark->y_00 = y + 1;
                        mark->x_01 = x;
                        mark->z_02 = rec->z_02;
                        if (mark->step_05 != 0) {
                            mark->count_03 += rec->count_03;
                        } else {
                            mark->count_03 = rec->count_03;
                        }
                        if (mark->count_03 < 0) {
                            mark->count_03 = 0;
                        } else if (mark->count_03 > LEVEL_MAX) {
                            mark->count_03 = LEVEL_MAX;
                        }
                        mark->flag_07 = 0;
                        mark->step_05++;
                        mark->frame_offset = random_upto(3);
                        idx = mark->z_02 * level_cells
                                + mark->y_00 * grid_height + mark->x_01;
                        byte_no = idx / 8;
                        n = idx % 8;
                        mask = 1;
                        mask <<= n;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
            }
            if (y - 1 >= 0) {
                cell = cell_address(x, y, rec->z_02);
                if (cell[2] == 0
                        || (kind = &mcd_records[cell[2]])->block_smoke == 0) {
                    mark = find_or_free_mark(x, y - 1, rec->z_02);
                    if (mark != NULL
                        && (mark->blast_kind == 0
                            || (mark->blast_kind == MARK_ACTIVE
                                && mark->step_05 != 0))) {
                        if (mark->blast_kind == 0) {
                            mark->count_03 = 0;
                        }
                        mark->blast_kind = MARK_ACTIVE;
                        mark->y_00 = y - 1;
                        mark->x_01 = x;
                        mark->z_02 = rec->z_02;
                        if (mark->step_05 != 0) {
                            mark->count_03 += rec->count_03;
                        } else {
                            mark->count_03 = rec->count_03;
                        }
                        if (mark->count_03 < 0) {
                            mark->count_03 = 0;
                        } else if (mark->count_03 > LEVEL_MAX) {
                            mark->count_03 = LEVEL_MAX;
                        }
                        mark->flag_07 = 0;
                        mark->step_05++;
                        mark->frame_offset = random_upto(3);
                        idx = mark->z_02 * level_cells
                                + mark->y_00 * grid_height + mark->x_01;
                        byte_no = idx / 8;
                        n = idx % 8;
                        mask = 1;
                        mask <<= n;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
            }
            if (x + 1 < grid_width) {
                cell = cell_address(x + 1, y, rec->z_02);
                if (cell[1] == 0
                        || (kind = &mcd_records[cell[1]])->block_smoke == 0) {
                    mark = find_or_free_mark(x + 1, y, rec->z_02);
                    if (mark != NULL
                        && (mark->blast_kind == 0
                            || (mark->blast_kind == MARK_ACTIVE
                                && mark->step_05 != 0))) {
                        if (mark->blast_kind == 0) {
                            mark->count_03 = 0;
                        }
                        mark->blast_kind = MARK_ACTIVE;
                        mark->y_00 = y;
                        mark->x_01 = x + 1;
                        mark->z_02 = rec->z_02;
                        if (mark->step_05 != 0) {
                            mark->count_03 += rec->count_03;
                        } else {
                            mark->count_03 = rec->count_03;
                        }
                        if (mark->count_03 < 0) {
                            mark->count_03 = 0;
                        } else if (mark->count_03 > LEVEL_MAX) {
                            mark->count_03 = LEVEL_MAX;
                        }
                        mark->flag_07 = 0;
                        mark->step_05++;
                        mark->frame_offset = random_upto(3);
                        idx = mark->z_02 * level_cells
                                + mark->y_00 * grid_height + mark->x_01;
                        byte_no = idx / 8;
                        n = idx % 8;
                        mask = 1;
                        mask <<= n;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
            }
            if (x - 1 >= 0) {
                cell = cell_address(x, y, rec->z_02);
                if (cell[1] == 0
                        || (kind = &mcd_records[cell[1]])->block_smoke == 0) {
                    mark = find_or_free_mark(x - 1, y, rec->z_02);
                    if (mark != NULL
                        && (mark->blast_kind == 0
                            || (mark->blast_kind == MARK_ACTIVE
                                && mark->step_05 != 0))) {
                        if (mark->blast_kind == 0) {
                            mark->count_03 = 0;
                        }
                        mark->blast_kind = MARK_ACTIVE;
                        mark->y_00 = y;
                        mark->x_01 = x - 1;
                        mark->z_02 = rec->z_02;
                        if (mark->step_05 != 0) {
                            mark->count_03 += rec->count_03;
                        } else {
                            mark->count_03 = rec->count_03;
                        }
                        if (mark->count_03 < 0) {
                            mark->count_03 = 0;
                        } else if (mark->count_03 > LEVEL_MAX) {
                            mark->count_03 = LEVEL_MAX;
                        }
                        mark->flag_07 = 0;
                        mark->step_05++;
                        mark->frame_offset = random_upto(3);
                        idx = mark->z_02 * level_cells
                                + mark->y_00 * grid_height + mark->x_01;
                        byte_no = idx / 8;
                        n = idx % 8;
                        mask = 1;
                        mask <<= n;
                        smoke_bitmap[byte_no] |= mask;
                    }
                }
            }
        } else {
            rec->blast_kind = 0;
            idx = rec->z_02 * level_cells + rec->y_00 * grid_height
                    + rec->x_01;
            byte_no = idx / 8;
            n = idx % 8;
            mask = 1;
            mask <<= n;
            mask = 0xff - mask;
            smoke_bitmap[byte_no] &= mask;
        }
    }
}
