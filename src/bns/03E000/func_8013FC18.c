#include "ctx.h"

typedef struct Entry38 {
    s8 pad0[0x1C];
    s16 unk1C;
    s8 pad1E[0x1A];
} Entry38;

typedef struct ArgStruct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s8 pad8[0xC];
    s16 unk14;
} ArgStruct;

typedef struct BigBlock {
    s8 pad0[0x8214];
    Entry38 *unk8214;
} BigBlock;

extern BigBlock D_800EC410;
extern s32 D_801413E8;

s32 func_8013FC18(ArgStruct *arg0) {
    Entry38 *e;

    e = &D_800EC410.unk8214[arg0->unk4];
    arg0->unk2 = 0;
    arg0->unk6 = 0;
    arg0->unk14 = 0;
    D_801413E8 = -1;
    e->unk1C = 0;
    return 0;
}
