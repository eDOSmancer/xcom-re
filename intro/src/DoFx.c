#include "game.h"

/*
 * @00010d8e: play the sound entries of the current flic frame. An entry
 * is due when its flic number and frame number match the flic being
 * shown. Its code (FxNum) selects the action: above 0x400 it sets the
 * flic speed to code - 0x400; 0x200 to 0x400 starts tune code - 0x200;
 * 0x100 to 0x1ff stops effect code - 0x100; below 0x100 starts effect
 * code with volume 0x7f and pan 0xa0.
 */
void DoFx(void)
{
    for (;;) {
        if (Sounds[SoundPointer].FlicNum == FliCount) {
            if (Sounds[SoundPointer].FrameNum == FrameCount) {
                if (Sounds[SoundPointer].FxNum > 0x400) {
                    FLIheader.Speed = Sounds[SoundPointer++].FxNum - 0x400;
                } else if (Sounds[SoundPointer].FxNum >= 0x200) {
                    StartTune(Sounds[SoundPointer++].FxNum - 0x200);
                } else if (Sounds[SoundPointer].FxNum >= 0x100) {
                    StopFx(Sounds[SoundPointer++].FxNum - 0x100);
                } else {
                    StartFx(Sounds[SoundPointer++].FxNum, 0x7f, 0xa0);
                }
            } else {
                break;
            }
        } else {
            break;
        }
    }
}
