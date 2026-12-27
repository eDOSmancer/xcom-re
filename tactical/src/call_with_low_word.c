#include "game.h"

/*
 * @00045310: passes its 16-bit argument on to wait_retrace as an int, with
 * the high half of the register cleared. The original jumps there, so this
 * is a tail call.
 */
void call_with_low_word(unsigned short code)
{
    wait_retrace(code);
}
