#include "game.h"

/*
 * @0001d520: sum over the entries of DAT_00062e9e of the count (the long at
 * offset 0) times the value (the word at offset 10).
 */
long sum_entry_products(void)
{
    unsigned long sum = 0;
    int i;

    for (i = 0; i < 91; i++) {
        sum += (unsigned long)DAT_00062e9e[i].unit_cost
            * DAT_00062e9e[i].quantity;
    }
    return sum;
}
