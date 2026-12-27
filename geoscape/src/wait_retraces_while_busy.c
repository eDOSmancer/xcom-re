#include "game.h"

/*
 * @00025ed0: wait for up to count retraces. The wait stops early when the
 * busy-wait flag mouse_button is cleared.
 */
void wait_retraces_while_busy(short count)
{
    short waited;

    waited = 0;
    if (count > 0) {
        while (mouse_button != 0) {
            wait_retraces(1);
            waited++;
            if (waited >= count) {
                break;
            }
        }
    }
}
