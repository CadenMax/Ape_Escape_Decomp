#include "ctx.h"

typedef struct Unk8013FA90A {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u8 pad2A[0x2];
    u16 unk2C;
    u8 pad2E[0x32];
    s16 unk60;
    u8 pad62[0x2];
    s16 unk64;
} Unk8013FA90A;

typedef struct Unk8013FA90B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013FA90B;

void func_8013FA90(Unk8013FA90A *arg0, Unk8013FA90B *arg1) {
    arg1->unk0 = arg0->unk24 + ((arg0->unk60 * 195) >> 9);
    arg1->unk2 = arg0->unk28 - 100;
    arg1->unk4 = arg0->unk2C + ((arg0->unk64 * 195) >> 9);
}
