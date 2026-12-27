#include "game.h"

#define FILL_MAX 0x65

/*
 * @0001f4f0: fill up to FILL_MAX bytes at offset 0x140 of the record with
 * one value. The count is clamped to FILL_MAX.
 */
void fill_bytes_140(unsigned char *rec, unsigned char count,
                    unsigned char value)
{
    unsigned char i;
    unsigned char *p;

    p = rec + 0x140;
    if (count > FILL_MAX) {
        count = FILL_MAX;
    }
    for (i = 0; i < count; i++) {
        *p = value;
        p++;
    }
}
