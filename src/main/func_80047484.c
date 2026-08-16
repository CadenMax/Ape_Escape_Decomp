#include "ctx.h"

typedef struct Unk80047484 {
    s8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Unk80047484;

typedef struct ScratchPad80047484 {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} ScratchPad80047484;

void func_80047484(Unk80047484 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ScratchPad80047484 *sp = (ScratchPad80047484 *)0x1F800000;

    arg0->unkA = ((arg0->unkA * (arg1 - 1)) + sp->unk0) / arg1;
    arg0->unkC = ((arg0->unkC * (arg2 - 1)) + (s16)sp->unk2) / arg2;
    arg0->unkE = ((arg0->unkE * (arg3 - 1)) + (s16)sp->unk4) / arg3;
}
