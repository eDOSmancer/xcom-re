#include "game.h"

/*
 * @0004bd2b: stop the music tune. Only when music is on: sets the
 * function number 0x108 in Regs.eax and calls the real-mode driver
 * through callreal().
 */
void StopTune(void)
{
    if (Music != NULL) {
        Regs.eax = 0x108;
        callreal(&Regs);
    }
}
