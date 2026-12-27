#include "game.h"

/*
 * @0001195f: shut the sound down: when sound was started, the driver
 * is set back (its register call 0x101, then 0x114), and unless the
 * card is number 3 the sound is stopped, the DMA back fill and the
 * play mode are reset when they were in use.
 */
void SoundShutDown(void)
{
    if (SoundInitted != 0) {
        Regs.eax = 0x101; /* driver function 0x101 */
        callreal(&Regs);
        Regs.eax = 0x114; /* driver function 0x114 */
        if (Config->Card != 3) { /* card number 3: nothing is stopped */
            StopSound();
            if (AUTOINITDMA != 0) {
                SetBackFillMode(0);
            }
            if (Stereo != 0) {
                SetPlayMode(0);
            }
        }
    }
}
