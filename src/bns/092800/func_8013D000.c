#include "ctx.h"

typedef struct Unk8013D000Sub {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Unk8013D000Sub;

typedef struct Unk800EC410 {
    u8 pad0[0x8214];
    Unk8013D000Sub *unk8214;
} Unk800EC410;

typedef struct Unk800B4E24 {
    u8 pad0[0x16];
    s16 unk16;
    s16 unk18;
    u8 pad1A[6];
} Unk800B4E24;

typedef struct Unk8013D000Arg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Unk8013D000Arg;

extern Unk800EC410 D_800EC410;
extern Unk800B4E24 *D_800B4E24;

s32 func_8013D000(Unk8013D000Arg *arg0) {
    Unk8013D000Sub *temp;
    s16 idx;

    arg0->unk6 = 0;
    arg0->unk2 = arg0->unk8;
    temp = &D_800EC410.unk8214[arg0->unk4];
    temp->unk18 |= 0x8000;
    idx = arg0->unkC;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0;
    }
    return 0;
}
