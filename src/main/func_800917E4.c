#include "ctx.h"

typedef struct Entry38 {
    s8 pad0[0xE];
    s16 unkE;
    s8 pad10[0x8];
    u16 unk18;
    s8 pad1A[0x1E];
} Entry38;

typedef struct Entry20 {
    s8 pad0[0x16];
    s16 unk16;
    s8 pad18[0x8];
} Entry20;

typedef struct UnkEC410 {
    s8 pad0[0x8214];
    Entry38 *unk8214;
} UnkEC410;

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Arg0;

extern UnkEC410 D_800EC410;
extern Entry20 *D_800B4E24;

s32 func_800917E4(Arg0 *arg0) {
    Entry38 *entry;
    s32 idx;

    entry = &D_800EC410.unk8214[arg0->unk4];
    idx = entry->unkE;
    entry->unk18 = (entry->unk18 & 0xFFF0) | 1;
    if (idx >= 0) {
        D_800B4E24[idx].unk16 = 0;
    }
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    return 0;
}
