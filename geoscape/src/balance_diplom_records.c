#include "game.h"

#define DIPLOM_COUNT 16
/* The value the field_1a values of all records are balanced to. */
#define DIPLOM_TOTAL 6000

/*
 * @00016100: give each of the 16 records a new field_1a: its base_value plus
 * a random amount below base_value. Then the sum of field_1a is brought to
 * DIPLOM_TOTAL by adding the same share to every record. A record whose
 * field_1a goes below zero gets funding_change cleared.
 */
void balance_diplom_records(void)
{
    int i;
    struct diplom_rec *rec;
    int total;

    i = 0;
    rec = diplom_table;
    while (i < DIPLOM_COUNT) {
        rec->month[11] = rec->base_value + random_upto(rec->base_value);
        rec++;
        i++;
    }

    total = 0;
    for (i = 0, rec = diplom_table; i < DIPLOM_COUNT; i++, rec++) {
        total += rec->month[11];
    }

    total = (DIPLOM_TOTAL - total) / DIPLOM_COUNT;
    for (i = 0, rec = diplom_table; i < DIPLOM_COUNT; i++, rec++) {
        rec->month[11] += total;
        if (rec->month[11] < 0) {
            rec->funding_change = 0;
        }
    }
}
