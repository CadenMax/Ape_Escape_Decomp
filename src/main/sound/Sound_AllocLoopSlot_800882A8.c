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

extern Unk800BF430 D_800BF430_soundLoops[24];

Unk800BF430 *Sound_AllocLoopSlot_800882A8(void) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        if (D_800BF430_soundLoops[i].unk0 < 0) {
            D_800BF430_soundLoops[i].unk14 = i;
            return &D_800BF430_soundLoops[i];
        }
    }
    return 0;
}
