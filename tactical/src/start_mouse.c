#include "game.h"

/*
 * @000101a0: start the mouse. Without one, mouse_off becomes -1 and the
 * result is 0. Otherwise the setup record at src and the second value are
 * kept, the flags are cleared and the timer is installed; the result is 1.
 */
int start_mouse(struct mouse_setup *src, int second)
{
    if (init_mouse() == 0) {
        mouse_off = -1;
        return 0;
    }
    DAT_00070cb0 = second;
    active_mouse_setup = *src;
    mouse_off = 0;
    tick_count = 0;
    install_timer();
    return 1;
}
