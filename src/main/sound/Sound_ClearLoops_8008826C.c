#include "ctx.h"

typedef struct Struct800BF430 {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    s16 unk4[7];
    s16 playing;                        // 1 while the handle plays, 0 after it is stopped or failed to start
    s16 slot;                           // own index in the table; -1 = free
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; probably positional: most callers passing 1 then set the volume with Sound_SetSEPosVolume
    s16 unk18[2];
} Struct800BF430;

extern Struct800BF430 D_800BF430_soundLoops[];

s32 Sound_ClearLoops_8008826C(void) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        D_800BF430_soundLoops[i].id = -1;
        D_800BF430_soundLoops[i].handle = -1;
        D_800BF430_soundLoops[i].playing = 0;
        D_800BF430_soundLoops[i].slot = -1;
        D_800BF430_soundLoops[i].quietStart = 0;
    }
    return 0;
}
