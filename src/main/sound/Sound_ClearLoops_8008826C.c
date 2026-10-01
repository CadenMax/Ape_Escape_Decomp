#include "ctx.h"

typedef struct Struct800BF430 {
    s16 unk0;
    s16 unk2;
    s16 unk4[7];
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18[2];
} Struct800BF430;

extern Struct800BF430 D_800BF430_soundLoops[];

s32 Sound_ClearLoops_8008826C(void) {
    s32 i;

    for (i = 0; i < 0x18; i++) {
        D_800BF430_soundLoops[i].unk0 = -1;
        D_800BF430_soundLoops[i].unk2 = -1;
        D_800BF430_soundLoops[i].unk12 = 0;
        D_800BF430_soundLoops[i].unk14 = -1;
        D_800BF430_soundLoops[i].unk16 = 0;
    }
    return 0;
}
