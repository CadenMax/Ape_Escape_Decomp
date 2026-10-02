#include "ctx.h"

typedef struct Unk800BF430 {
    s16 id;                             // sound id; high nibble = type (0 plain; 0x1000 no position, volume set only while a transition runs (0x1000 scaled by the transition timer); 0x2000 point; 0x3000/0x4000 line; 0x5000 kept by Sound_StartRoomLoops; 0x6000 follows a monkey; 0x7000 follows posPtr); -1 = free
    s16 handle;                         // Snd_PlaySE/Snd_PlaySEEx result (SndSeq slot); -1 = none
    u8 pad4[0x12];
    s16 quietStart;                     // 1 = Sound_PlayLooped(1, ...) started it through Snd_PlaySEEx at volume 1/1 (of 0x1000), and Sound_SetLoopsAudible(1) leaves its volume alone; only plain (type 0) ids store it; probably positional: most callers passing 1 then set the volume with Sound_SetSEPosVolume
    u8 pad18[0x4];
} Unk800BF430;

extern Unk800BF430 D_800BF430_soundLoops[];
extern void Snd_SetSEVolScale_800A3650(s16, s16, s16);

s32 Sound_SetLoopsAudible_80086860(s32 audible) {
    Unk800BF430 *p;
    s16 vol[2];
    s16 t;
    s32 i;

    for (i = 0; i < 0x18; i++) {
        p = &D_800BF430_soundLoops[i];
        if (p->id < 0) continue;
        if (p->handle < 0) continue;
        t = p->id & 0xF000;
        if (audible == 0) {
            if (t < 0x6000 && t != 0) continue;
            vol[1] = 0;
            vol[0] = 0;
            Snd_SetSEVolScale_800A3650(p->handle, 0, 0);
        } else {
            if (t != 0) continue;
            if (p->quietStart == 1) continue;
            Snd_SetSEVolScale_800A3650(p->handle, 0x1000, 0x1000);
        }
    }
    return 0;
}
