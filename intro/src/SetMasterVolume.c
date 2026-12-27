#include "game.h"

/*
 * @000119e3: set the master volume of the sound driver. The driver is
 * called through the real-mode register block: AX = 0x106 (the call
 * number), BX = the volume.
 */
void SetMasterVolume(int Vol)
{
    Regs.ebx = Vol;
    Regs.eax = 0x106;
    callreal(&Regs);
}
