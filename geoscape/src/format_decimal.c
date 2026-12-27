#include "game.h"

/*
 * @00039e90: write a 16-bit value as decimal digits into number_text,
 * leaving out leading zeros. The units digit is always written. Returns
 * number_text.
 */
char *format_decimal(short value)
{
    short thousands = 0;
    short hundreds = 0;
    short tens = 0;
    short pos = 0;
    short wrote = 0;

    while (value >= 1000) {
        value -= 1000;
        thousands++;
    }
    while (value >= 100) {
        value -= 100;
        hundreds++;
    }
    while (value >= 10) {
        value -= 10;
        tens++;
    }
    if (thousands != 0) {
        number_text[pos] = thousands + '0';
        wrote = 1;
        pos++;
    }
    if (hundreds != 0 || wrote) {
        number_text[pos] = hundreds + '0';
        wrote = 1;
        pos++;
    }
    if (tens != 0 || wrote) {
        number_text[pos] = tens + '0';
        pos++;
    }
    number_text[pos] = value + '0';
    pos++;
    number_text[pos] = '\0';
    return number_text;
}
