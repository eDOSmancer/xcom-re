#include "game.h"

/* Value of a free cell of the cell type counted below. */
#define CELL_VALUE 500

/*
 * @00020f00: score of unit `id`, from its base and its transfers.
 * Counts the free cells of type 7 in the base grid, then forms a weighted
 * sum of the base's 96 words and of the transfers of this unit. Stores
 * the sum (low 16 bits) in store_value_sum and the score in cell_score.
 * Returns the score minus the sum.
 */
short base_score(short id)
{
    struct transfer_rec *xfer;
    struct base_rec *base;
    short i;
    short j;

    base = &baselist[location[id].unit];
    xfer = transfer;
    cell_score = 0;
    store_value_sum = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            /* 7: cell type counted */
            if (base->module[i][j] == 7 && base->days_left[i][j] == 0) {
                cell_score += CELL_VALUE;
            }
        }
    }
    for (i = 0; i < 96; i++) {
        store_value_sum += store_weights[i] * base->stores[i];
    }
    for (i = 0; i < 100; i++, xfer++) {
        if (xfer->quantity != 0 && xfer->kind == 0 && xfer->to_base == id) {
            store_value_sum += store_weights[xfer->item] * xfer->quantity;
        }
    }
    return cell_score - store_value_sum;
}
