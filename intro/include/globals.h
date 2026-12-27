/* Shared variables: one extern per line, followed by a comment with @ and its address. */
extern short Quit; /* @000201dc */
extern int MusicVol; /* @000201de */
extern int FootStep; /* @000201e2 */
extern unsigned long BiggestFrame; /* @000201e6 */
extern unsigned long AverageFrameSize; /* @000201ea */
extern short FrameCount; /* @000201ee */
extern short FliCount; /* @000201f0 */
extern void *Palsegoff; /* @000201f2 */
extern void *Buffsegoff; /* @000201f6 */
extern unsigned short Atmos; /* @000201fa */
extern int X; /* @000201fc */
extern struct SOUNDENTRY Sounds[105]; /* @00020200 */
extern short SoundPointer; /* @0002040d */
extern struct FLIENTRY FliEntries[20]; /* @0002040f */
extern signed char HoldMode; /* @00020757 */
extern unsigned short FootCount; /* @0002078c */
extern short TimerCounter; /* @0002078e */
extern char *currentbuffer; /* @00020790 */
extern short EffectsInCatFile; /* @00020794 */
extern short MaxSoundBuffers; /* @00020796 */
extern int SoundInitted; /* @00020798 */
extern char *SampleBuffers[50]; /* @0002079c */
extern short SamplePriorities[50]; /* @00020864 */
extern short SampleResident[50]; /* @000208c8 */
extern short SampleAge[50]; /* @0002092c */
extern unsigned short SampleLength[50]; /* @00020990 */
extern unsigned short PanVals[8]; /* @000209f4 */
extern unsigned short LeftVals[10]; /* @00020a04 */
extern unsigned short RightVals[10]; /* @00020a18 */
extern unsigned short Stereo; /* @00020a2c */
extern short AUTOINITDMA; /* @00020a2e */
extern short BuffXor; /* @00020a30 */
extern short DMALOAD; /* @00020a32 */
extern short *Semaphore; /* @00020a34 */
extern long Offset; /* @00020a38 */
extern long Len; /* @00020a3c */
extern short NumBuffers; /* @00020a40 */
extern int SegMent; /* @00020a42 */
extern short TuneNum; /* @00020a46 */
extern unsigned char O; /* @00020a48 */
extern short SP; /* @00020a49 */
extern struct PATCH Patches[50]; /* @00020a4b */
extern unsigned short FootXor; /* @00020ba9 */
extern char Feet[7]; /* @00020bab */
extern unsigned short PanTab[10]; /* @00020bb2 */
extern struct FrameHeader FrameHeader; /* @00020f04 */
extern struct FLIheader FLIheader; /* @00020f14 */
extern unsigned char tmppal[768]; /* @00020f94 */
extern void *paltable; /* @00021294 */
extern FILE *fp; /* @00021298 */
extern void *FlicSeg; /* @0002129c */
extern union REGS regs; /* @000212a0 */
extern struct SREGS sregs; /* @000212bc */
extern unsigned long OldTimerIntAdd; /* @000212c8 */
extern struct ChunkHeader ChunkHeader; /* @000212cc */
extern short Jiffies; /* @000212d2 */
extern short HighFadeLimit; /* @000212d4 */
extern short FirstFrame; /* @000212d6 */
extern short LowFadeLimit; /* @000212d8 */
extern short LoopCount; /* @000212da */
extern short FrameHold; /* @000212dc */
extern short InFade; /* @000212de */
extern short OutFade; /* @000212e0 */
extern short VblCount; /* @000212e2 */
extern unsigned short OldTimerIntSeg; /* @000212e4 */
extern char DriveName[5]; /* @000212e6 */
extern short LeftVols[8]; /* @000212ec */
extern short RightVols[8]; /* @000212fc */
extern short SampleVol[8]; /* @0002130c */
extern unsigned long Offs[100]; /* @0002131c */
extern short Surround[8]; /* @000214ac */
extern char *IntroSampleBuffers[50]; /* @000214bc */
extern unsigned long Lens[100]; /* @00021584 */
extern short BufferPriorities[8]; /* @00021714 */
extern char *Pointers[8]; /* @00021724 */
extern long Counters[8]; /* @00021744 */
extern unsigned short BufferPlaying[8]; /* @00021764 */
extern char *Music; /* @00021774 */
extern char *I; /* @00021778 */
extern unsigned char Priorities[100]; /* @0002177c */
extern SNDSTRUC *Sound; /* @000217e0 */
extern short SamplePlaying[50]; /* @000217e4 */
extern struct CONFIG *Config; /* @00021848 */
extern char *Buffer; /* @0002184c */
extern RMC_BLK Regs; /* @00021850 */
extern RMC_BLK IntRegs; /* @00021882 */
extern short BufferPointer; /* @000218b4 */
extern short SamplePointer; /* @000218b6 */
extern short Priority; /* @000218b8 */
extern int printf(const char *format, ...); /* @00013c22 */
extern int rand(void); /* @00013c4a */
extern char BigFootFormat[13]; /* @0002016b */
extern char ReadMode[3]; /* @00020011 */
extern char SoundInit2Text[14]; /* @00020178 */
