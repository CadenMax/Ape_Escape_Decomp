#include "ctx.h"

typedef struct Unk800BF430 {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    u8 pad4[0x18];
} Unk800BF430;

extern Unk800BF430 D_800BF430_soundLoops[];

s16 Sound_FindLoopHandle_80088358(s16 sound) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        if (D_800BF430_soundLoops[i].id == sound) {
            return D_800BF430_soundLoops[i].handle;
        }
    }

    return -1;
}
