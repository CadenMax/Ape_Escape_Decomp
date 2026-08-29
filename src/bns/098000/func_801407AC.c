#include "ctx.h"

typedef struct UnkA {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} UnkA;

typedef struct UnkB {
    u8 unk00[8];
    s16 unk08;
    s16 unk0A;
    u8 unk0C[0xC];
} UnkB;

typedef struct UnkRoot {
    u8 unk0000[0x8214];
    UnkA *unk8214;
    u8 unk8218[0x10];
    UnkB *unk8228;
} UnkRoot;

extern UnkRoot D_800EC410;

s32 func_801407AC(s16 arg0, s16 arg1) {
    UnkA *a;

    if (arg1 >= 0) {
        a = &D_800EC410.unk8214[arg1];
        a->unk18 &= 0x7FFF;
    }
    if (arg0 < 0) {
        return 0;
    }
    func_801407AC(D_800EC410.unk8228[arg0].unk08,
                  D_800EC410.unk8228[arg0].unk0A);
    return 0;
}
