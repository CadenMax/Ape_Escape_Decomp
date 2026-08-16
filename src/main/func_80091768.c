#include "ctx.h"

typedef struct Entry38 {
    /* 0x00 */ char pad0[0x8];
    /* 0x08 */ s16 unk8;
    /* 0x0A */ char padA[0x4];
    /* 0x0E */ s16 unkE;
    /* 0x10 */ char pad10[0x8];
    /* 0x18 */ u16 unk18;
    /* 0x1A */ char pad1A[0x1E];
} Entry38;

typedef struct Entry20 {
    /* 0x00 */ char pad0[0x16];
    /* 0x16 */ s16 unk16;
    /* 0x18 */ char pad18[0x8];
} Entry20;

typedef struct Arg0 {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
} Arg0;

typedef struct Struct800EC410 {
    /* 0x0000 */ char pad0[0x8214];
    /* 0x8214 */ Entry38 *unk8214;
} Struct800EC410;

extern Struct800EC410 D_800EC410;
extern Entry20 *D_800B4E24;

s32 func_80091768(Arg0 *arg0) {
    Entry38 *entry;
    s32 idx;

    entry = &D_800EC410.unk8214[arg0->unk4];
    entry->unk18 = (entry->unk18 & 0xFFF0) | 1;
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    if (arg0->unk8 == 0) {
        idx = entry->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0;
        }
    }
    return 0;
}
