/* flags: -4r -oaxet */
#include <string.h>
#include "game.h"

/*
 * Opcodes of a packed picture (the .SPK files of the game): a stream of
 * 16 bit words, the picture is made of pairs of pixels.
 */
#define PICTURE_END     0xfffd          /* end of the picture */
#define PICTURE_COPY    0xfffe          /* count, then count words of pixels */
#define PICTURE_SKIP    0xffff          /* count of words to leave alone */

/*
 * @00013223: unpack a picture into target. Words that are not an opcode end
 * it as well (the routine puts 1 into eax for that and 0 for the end opcode,
 * but no caller looks at it, so the prototype says void).
 */
void unpack_picture(void *packed, void *target)
{
    unsigned short *code;
    unsigned short *pixels;
    unsigned short opcode;
    unsigned short count;

    code = packed;
    pixels = target;
    for (;;) {
        opcode = *code++;
        if (opcode == PICTURE_COPY) {
            count = *code++;
            memcpy(pixels, code, count * 2);
            code += count;
            pixels += count;
        } else if (opcode == PICTURE_SKIP) {
            /* the byte count is a 16 bit number: it wraps */
            pixels = (unsigned short *)((char *)pixels
                + (unsigned short)(*code++ * 2));
        } else {
            return;
        }
    }
}
