#include "ctx.h"

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x12];
    s16 unk16;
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
        if (p->unk0 < 0) continue;
        if (p->unk2 < 0) continue;
        t = p->unk0 & 0xF000;
        if (audible == 0) {
            if (t < 0x6000 && t != 0) continue;
            vol[1] = 0;
            vol[0] = 0;
            Snd_SetSEVolScale_800A3650(p->unk2, 0, 0);
        } else {
            if (t != 0) continue;
            if (p->unk16 == 1) continue;
            Snd_SetSEVolScale_800A3650(p->unk2, 0x1000, 0x1000);
        }
    }
    return 0;
}
