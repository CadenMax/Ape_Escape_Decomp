#include "ctx.h"

typedef struct Entry38 {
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
    u16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20[6];
} Entry38;

typedef struct Entry20 {
    s16 unk0[11];
    s16 unk16;
    s16 unk18[4];
} Entry20;

typedef struct Arg0 {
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
} Arg0;

typedef struct Unk800EC410 {
    u8 pad0[0x8214];
    Entry38 *unk8214;
} Unk800EC410;

extern Unk800EC410 D_800EC410;
extern Entry20 *D_800B4E24;

s32 func_80091438(Arg0 *arg0) {
    Entry38 *entry;
    s32 idx;

    entry = &D_800EC410.unk8214[arg0->unk4];
    if (arg0->unkA == 0) {
        arg0->unk2 = 0;
        arg0->unk6 = 3;
        arg0->unkA = 0;
        arg0->unk16 = 0;
    } else {
        arg0->unk2 = 1;
        idx = entry->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
        entry->unk18 = entry->unk18 | 0x8000;
    }
    return 0;
}
