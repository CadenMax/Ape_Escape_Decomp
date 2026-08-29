#include "ctx.h"

typedef struct {
    u8 unk00[0x18];
    u16 unk18;
    u8 unk1A[0x1E];
} StructA;

typedef struct {
    s16 unk00;
    s16 unk02;
    u8 unk04[0x14];
} StructB;

typedef struct {
    u8 unk0000[0x8214];
    StructA *unk8214;
    u8 unk8218[0x10];
    StructB *unk8228;
} Globals;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Globals D_800EC410;

s32 func_8013D8D8(Arg *arg0) {
    StructA *a;
    StructB *b;

    a = &D_800EC410.unk8214[arg0->unk4];
    a->unk18 = (a->unk18 & 0xFFF0) | 1;
    b = &D_800EC410.unk8228[arg0->unkE];
    b->unk02 = 5;
    arg0->unk2 = 1;
    arg0->unk6 = 0;
    return 0;
}
