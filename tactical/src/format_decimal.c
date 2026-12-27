#include "game.h"

/*
 * @00036f10: writes value as decimal digits into number_text, leaving out
 * leading zeros; the units digit is always written. text_x is first set
 * from DAT_0008ca7c. Returns number_text.
 */
char *format_decimal(short value)
{
    short thousands = 0;
    short hundreds = 0;
    short tens = 0;
    short pos = 0;

    text_x = DAT_0008ca7c;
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
        pos++;
    }
    if (hundreds != 0) {
        number_text[pos] = hundreds + '0';
        pos++;
    }
    if (tens != 0) {
        number_text[pos] = tens + '0';
        pos++;
    }
    number_text[pos] = value + '0';
    pos++;
    number_text[pos] = '\0';
    return number_text;
}
