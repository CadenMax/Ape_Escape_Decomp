#include "ctx.h"

typedef struct Thing {
    u8 pad[0x12];
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Thing;

typedef struct Scratch {
    u8 pad[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Scratch;

void func_80047578(Thing *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Scratch *p = (Scratch *)0x1F800000;

    arg0->unk12 = ((arg0->unk12 * (arg1 - 1)) + p->unk8) / arg1;
    arg0->unk14 = ((arg0->unk14 * (arg2 - 1)) + p->unkA) / arg2;
    arg0->unk16 = ((arg0->unk16 * (arg3 - 1)) + p->unkC) / arg3;
}
