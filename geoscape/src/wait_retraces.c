#include "game.h"

/*
 * @0003e6e0: wait for count vertical retraces, the count being an unsigned
 * 16-bit value. Passes it on to wait_retrace.
 */
void wait_retraces(unsigned short count)
{
    wait_retrace(count);
}
