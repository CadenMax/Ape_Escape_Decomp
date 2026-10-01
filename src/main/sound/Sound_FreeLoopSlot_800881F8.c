#include "ctx.h"

typedef struct Unk800BF430 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
} Unk800BF430;

extern Unk800BF430 D_800BF430_soundLoops[];
extern void Snd_StopSE_800A337C(s32);

s32 Sound_FreeLoopSlot_800881F8(s32 slot) {
    Unk800BF430 *p;
    Unk800BF430 *base;

    if (slot < 0) {
        return 0;
    }
    base = D_800BF430_soundLoops;
    p = base + slot;
    if (p->unk2 >= 0) {
        Snd_StopSE_800A337C(p->unk2);
    }
    p->unk0 = -1;
    p->unk2 = -1;
    p->unk12 = 0;
    p->unk14 = -1;
    p->unk16 = 0;
    return 0;
}
