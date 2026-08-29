#include "ctx.h"

typedef struct UnkA {
    char pad0[0x18];
    u16 unk18;
    char pad1A[0x1E];
} UnkA;

typedef struct UnkB {
    char pad0[8];
    s16 unk8;
    s16 unkA;
    char padC[0xC];
} UnkB;

typedef struct UnkGlobal {
    char pad0[0x8214];
    UnkA *unk8214;
    char pad8218[0x10];
    UnkB *unk8228;
} UnkGlobal;

extern UnkGlobal D_800EC410;

s32 func_80140710(s16 arg0, s16 arg1);

s32 func_80140710(s16 arg0, s16 arg1) {
    UnkA *a;

    if (arg1 >= 0) {
        a = &D_800EC410.unk8214[arg1];
        a->unk18 |= 0x8000;
    }
    if (arg0 < 0) {
        return 0;
    }
    func_80140710(D_800EC410.unk8228[arg0].unk8, D_800EC410.unk8228[arg0].unkA);
    return 0;
}
