#include "ctx.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    char padA[0x18 - 0xA];
} UnkA;

typedef struct UnkB {
    char pad0[0xE];
    s16 unkE;
    char pad10[0x18 - 0x10];
    u16 unk18;
    char pad1A[0x38 - 0x1A];
} UnkB;

typedef struct UnkC {
    char pad0[0x16];
    u16 unk16;
    char pad18[0x20 - 0x18];
} UnkC;

typedef struct Globals {
    char pad0[0x8214];
    UnkB *unk8214;
    char pad8218[0x8228 - 0x8218];
    UnkA *unk8228;
} Globals;

extern Globals D_800EC410;
extern UnkC *D_800B4E24;

s32 func_8013DC70(s32 arg0, s16 arg1) {
    UnkA *a;
    UnkB *b;
    s16 idx;

    a = &D_800EC410.unk8228[arg0];
    b = &D_800EC410.unk8214[a->unk4];
    b->unk18 = (b->unk18 & 0xFFF0) | 2;
    if (a->unk8 == 0) {
        idx = b->unkE;
        if (idx >= 0) {
            D_800B4E24[idx].unk16 = 0xFFFF;
        }
    }
    a->unk2 = arg1;
    return 0;
}
