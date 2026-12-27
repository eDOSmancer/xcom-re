#include <stdio.h>
#include "game.h"

#define FRAME_MAGIC     0xf1fa  /* magic of a FLI frame */
#define SCREEN_WIDTH    0x140   /* 320 pixels per line */
#define CHUNK_DATA(ch)  ((unsigned char *)(ch) + sizeof(struct ChunkHeader))

/*
 * @000104ab: show the next frame of the FLI in Buffsegoff: read it from
 * fp, wait until VblCount reaches the frame speed, then run each chunk
 * (colour map, lines, black screen, runs, copy) in order. Chunk types 0xb
 * to 0x10; 0xe does nothing. Fades in the palette at the end if InFade
 * is set. c is not used by the code; it keeps the frame layout.
 */
void DrawFrame(void)
{
    short c;
    short i;
    char *cp;
    struct ChunkHeader *Ch;

    fread(&FrameHeader, 1, sizeof(FrameHeader), fp);
    if (FrameHeader.Magic == FRAME_MAGIC) {
        fread(Buffsegoff, 1, FrameHeader.Size - sizeof(FrameHeader), fp);
        Ch = (struct ChunkHeader *)Buffsegoff;
        while (VblCount < FLIheader.Speed)
            ; /* VOID */
        VblCount = 0;
        for (i = 0; i < FrameHeader.Chunks; i++) {
            switch (Ch->Type) {
            case 0xb:
                ScanColorMap(CHUNK_DATA(Ch));
                break;
            case 0xc:
                ScanLine(CHUNK_DATA(Ch), SCREEN_WIDTH);
                break;
            case 0xd:
                BlackScreen();
                break;
            case 0xf:
                ScanBRun(CHUNK_DATA(Ch), SCREEN_WIDTH);
                break;
            case 0x10:
                CopyScreen((unsigned long *)CHUNK_DATA(Ch), SCREEN_WIDTH);
                break;
            }
            cp = (char *)Ch;
            cp += Ch->Size;
            Ch = (struct ChunkHeader *)cp;
        }
        if (InFade != 0) {
            FadeIn(paltable, InFade);
        }
    }
    FirstFrame = 0;
}
