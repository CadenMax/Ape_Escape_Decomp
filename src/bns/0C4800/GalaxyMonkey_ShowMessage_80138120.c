#include "ctx.h"

typedef struct Unk8013FCC0 {
    u16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Unk8013FCC0;

extern Unk8013FCC0 D_8013FCC0;

void GalaxyMonkey_ShowMessage_80138120(s16 arg0, s16 arg1, s32 arg2, s16 arg3) {
    D_8013FCC0.unkC = arg0;
    D_8013FCC0.unkE = arg1;
    D_8013FCC0.unk8 = arg2;
    D_8013FCC0.unk10 = arg3;
    D_8013FCC0.unk14 = 1;
    D_8013FCC0.unk12 = 0;
    D_8013FCC0.unk16 = D_8013FCC0.unk0;
}
