#include <malloc.h>
#include "game.h"

#define SAMPLE_SLOTS        50          /* entries of the sample tables */
#define NO_PRIORITY         0x3e7       /* 999: lower than any sound */
#define MAX_SOUND_BUFFERS   16          /* sample buffers tried at most */
#define SAMPLE_BUFFER_BYTES 0x61a8      /* 25000 bytes per sample buffer */
#define DMA_BUFFER_BYTES    0x800       /* 2 KB checked and cleared at once */
#define SOUND_BUFFER_BYTES  0xc00       /* 3 KB DMA buffer */
#define MUSIC_BYTES         0x80e8      /* 33000 bytes for the music */
#define SILENCE             0x80        /* silence in 8-bit sound */
#define SAMPLE_RATE         0x2b11      /* 11025 Hz */
#define DMA_LOAD_BYTES      0x400       /* DMALOAD: first DMA block */
#define VOICES              8           /* entries of the voice tables */
#define FULL_VOLUME         0x80        /* starting volume of each voice */

/*
 * @000113a2: start the sound system. Reads sound\sound.cfg, allocates the
 * DOS memory for the DMA buffers, the sound structure and the music, then
 * reads the index of sound\sample3.cat (offset, length and priority of each
 * sample) and loads the samples. Ends by setting SoundInitted. The original
 * does not set a return value: the caller ignores it.
 */
int SoundInit(void)
{
    unsigned short fp;
    unsigned short Max;
    int i;

    Message("In SOUNDINIT. New version 3:24PM");
    Config = AllocDosMem(sizeof(struct CONFIG), &SegMent);
    for (i = 0; i < SAMPLE_SLOTS; i++) {
        SampleBuffers[i] = NULL;
        SamplePriorities[i] = NO_PRIORITY;
        SampleResident[i] = -1;
        SampleAge[i] = 0;
        SampleLength[i] = 0;
        SamplePlaying[i] = -1;
    }
    fp = DosOpen("sound\\sound.cfg", "rb");
    if (fp != 0) {
        DosRead(Config, sizeof(struct CONFIG), fp);
        DosClose(fp);
    }
    Message("New version of lib. (ULTRASOUND TEST)");
    SetDPMIMode(0);
    if (Config->Card != 2) {
        SetDPMIMode(1);
    }
    Message("Allocating memory");
    Sound = AllocDosMem(sizeof(SNDSTRUC), &SegMent);
    Buffer = AllocDosMem(SOUND_BUFFER_BYTES, &SegMent);
    Music = AllocDosMem(MUSIC_BYTES, &SegMent);
    currentbuffer = Buffer;
    if (Config->Card != 3) {
        i = 0;
        MaxSoundBuffers = 0;
        for (; i < MAX_SOUND_BUFFERS; i++) {
            SampleBuffers[i] = _nmalloc(SAMPLE_BUFFER_BYTES);
            if (SampleBuffers[i] == NULL) {
                break;
            }
            MaxSoundBuffers++;
        }
    }
    NumBuffers = Config->Reserved2;
    if (NumBuffers > VOICES) {
        NumBuffers = VOICES;
    }
    Message("Verifying DMA");
    if (Config->Card != 3) {
        for (;;) {
            if (VerifyDMA(currentbuffer, DMA_BUFFER_BYTES) == 0) {
                currentbuffer += 10;
            } else {
                break;
            }
        }
        AUTOINITDMA = 0;
        DMALOAD = 0;
        BuffXor = 0;
        Sound->sndlen = DMA_LOAD_BYTES;
        Sound->sound = (char *)RealPtr(currentbuffer);
        Sound->frequency = SAMPLE_RATE;
        Message("Nullsound");
        NullSound(currentbuffer, DMA_BUFFER_BYTES, SILENCE);
        SetBackFillMode(0);
        Stereo = 0;
        Message("Setting BackFill");
        if (AudioCapabilities() & 0x200) {
            Message("Capable of AUTOINIT DMA");
            AUTOINITDMA = 1;
            DMALOAD = 0x400;
            Sound->sndlen = 0x800;
            SetBackFillMode(1);
        } else {
            Message("No AUTOINITDMA");
        }
        Message("Setting play mode");
        SetPlayMode(0);
        if (AudioCapabilities() & 0x80) {
            Message("Stereo enabled");
            SetPlayMode(1);
            Stereo = 1;
        }
        Message("Report Semaphore");
        Semaphore = ReportSemaphoreAddress();
        for (i = 0; i < VOICES; i++) {
            Counters[i] = 0;
            Pointers[i] = (char *)(Surround[i] = 0);
            BufferPriorities[i] = NO_PRIORITY;
            BufferPlaying[i] = -1;
            LeftVols[i] = RightVols[i] = SampleVol[i] = FULL_VOLUME;
        }
        Message("About to start sound");
        if (Config->Card == 2) {
            DigPlay(Sound);
        } else {
            DigPlayDPMI(Sound);
        }
        Message("Playing sound.");
        fp = DosOpen("sound\\sample3.cat", "rb");
        if (fp != 0) {
            DosRead(&Offset, 4, fp);
            EffectsInCatFile = Offset / 8;
            Max = EffectsInCatFile;
            for (i = 0; i < Max; i++) {
                DosSeek(fp, i * 8, 0);
                DosRead(&Offset, 4, fp);
                DosRead(&Len, 4, fp);
                Offs[i] = Offset;
                Lens[i] = Len;
                DosSeek(fp, Offset + 1, 0);
                DosRead(&Priorities[i], 1, fp);
                Priorities[i] -= '0';
            }
            DosClose(fp);
        }
        LoadSamples();
    }
    if (Config->MusicCard != 4) {
        Regs.eax = 0x100;
        Regs.edx = RealPtr(Config);
        callreal(&Regs);
        Regs.eax = 0x10d;
        Regs.ebx = 0x8c;
        callreal(&Regs);
    }
    SoundInitted = 1;
}
