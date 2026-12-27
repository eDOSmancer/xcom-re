#include <malloc.h>
#include "game.h"

#define SAMPLE_SLOTS        32          /* entries of the sample tables */
#define NO_PRIORITY         999         /* lower than any sound */
#define MAX_SOUND_BUFFERS   16          /* sample buffers tried at most */
#define SAMPLE_BUFFER_BYTES 0x61a8      /* 25000 bytes per sample buffer */
#define DMA_BUFFER_BYTES    0x800       /* 2 KB checked and cleared at once */
#define DMA_STEP            10          /* the DMA buffer moves 10 bytes */
#define SOUND_BUFFER_BYTES  0xc00       /* 3 KB DMA buffer */
#define MUSIC_BYTES         0x80e8      /* 33000 bytes for the music */
#define VOICES              8           /* entries of the voice tables */
#define FULL_VOLUME         0x80        /* starting volume of each voice */
#define NO_MUSIC_CARD       4           /* music card with no driver */
#define NO_SAMPLE_CARD      3           /* card number that plays no samples */
#define CAT_ENTRY_BYTES     8           /* offset and length of one effect */
#define DRIVER_INIT         0x100       /* music driver call: set up */
#define DRIVER_START        0x10d       /* music driver call: start */
#define DRIVER_ARG          0x46        /* argument of the start call */

/*
 * @0004b859: the rest of the sound start-up, after the driver was found.
 * Reads sound\sound.cfg into Config, clears the sample slots, allocates
 * the DOS memory for the sound structure, the DMA buffer and the music,
 * tries to get up to 16 sample buffers, finds the first DMA block that
 * verifies, clears the voices and starts the sound. Then it reads the
 * index of sound\sample2.cat (offset, length and priority of each effect)
 * and sets up the music driver. Ends by setting SoundInitted and loading
 * tune 17. The
 * original sets no return value.
 */
void SoundInit(void)
{
    unsigned short fp;
    unsigned short Max;
    int i;

    Config = AllocDosMem(sizeof(struct CONFIG), &SegMent);
    for (i = 0; i < SAMPLE_SLOTS; i++) {
        sample_buffers[i] = NULL;
        buffer_priority[i] = NO_PRIORITY;
        SampleResident[i] = -1;
        SampleAge[i] = 0;
        buffer_length[i] = 0;
        SamplePlaying[i] = -1;
    }
    fp = DosOpen("sound\\sound.cfg", "rb");
    if (fp != 0) {
        DosRead(Config, sizeof(struct CONFIG), fp);
        DosClose(fp);
    }
    Sound = AllocDosMem(sizeof(SNDSTRUC), &SegMent);
    Buffer = AllocDosMem(SOUND_BUFFER_BYTES, &SegMent);
    Music = AllocDosMem(MUSIC_BYTES, &SegMent);
    currentbuffer = Buffer;
    if (Config->Card != NO_SAMPLE_CARD) {
        i = 0;
        MaxSoundBuffers = 0;
        for (; i < MAX_SOUND_BUFFERS; i++) {
            sample_buffers[i] = _nmalloc(SAMPLE_BUFFER_BYTES);
            if (sample_buffers[i] == NULL) {
                break;
            }
            MaxSoundBuffers++;
        }
    }
    NumBuffers = Config->Reserved2;
    if (NumBuffers > VOICES) {
        NumBuffers = VOICES;
    }
    if (Config->Card != NO_SAMPLE_CARD) {
        for (;;) {
            if (VerifyDMA(currentbuffer, DMA_BUFFER_BYTES) == 0) {
                currentbuffer += DMA_STEP;
            } else {
                break;
            }
        }
        for (i = 0; i < VOICES; i++) {
            Counters[i] = 0;
            Pointers[i] = (char *)(Surround[i] = 0);
            BufferPriorities[i] = NO_PRIORITY;
            BufferPlaying[i] = -1;
            LeftVols[i] = RightVols[i] = SampleVol[i] = FULL_VOLUME;
        }
        open_sound_device();
        fp = DosOpen("sound\\sample2.cat", "rb");
        if (fp != 0) {
            DosRead(&data_offset, sizeof(long), fp);
            EffectsInCatFile = data_offset / CAT_ENTRY_BYTES;
            Max = EffectsInCatFile;
            for (i = 0; i < Max; i++) {
                DosSeek(fp, i * CAT_ENTRY_BYTES, 0);
                DosRead(&data_offset, sizeof(long), fp);
                DosRead(&load_length, sizeof(long), fp);
                sample_offset[i] = data_offset;
                sample_length[i] = load_length;
                DosSeek(fp, data_offset + 1, 0);
                DosRead(&sample_priority[i], 1, fp);
                sample_priority[i] -= '0';
            }
            DosClose(fp);
        }
    }
    if (Config->MusicCard != NO_MUSIC_CARD) {
        Regs.eax = DRIVER_INIT;
        Regs.edx = RealPtr(Config);
        callreal(&Regs);
        Regs.eax = DRIVER_START;
        Regs.ebx = DRIVER_ARG;
        callreal(&Regs);
    }
    SoundInitted = 1;
    load_tune(17);
}
