#include "ctx.h"

typedef struct UnkA {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    s16 unk6;
    u8  pad8[0x20];
    u16 unk28;
    u8  pad2A[0xE];
} UnkA;

typedef struct UnkB {
    s16 unk0;
    s16 unk2;
    u8  pad4[0x14];
} UnkB;

typedef struct UnkArg {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
} UnkArg;

typedef struct UnkGlobal {
    u8 pad0[0x8214];
    UnkA *unk8214;
    u8 pad8218[0x10];
    UnkB *unk8228;
} UnkGlobal;

extern UnkGlobal D_800EC410;

s32 func_80142FD8(UnkArg *arg0) {
    UnkA *temp;
    UnkB *temp2;

    temp = D_800EC410.unk8214 + arg0->unk4;
    temp2 = D_800EC410.unk8228 + arg0->unk8;
    if (temp2->unk2 == 1) {
        arg0->unk2 = 2;
        temp->unk4 = temp->unk4 + arg0->unkC;
    } else {
        arg0->unk2 = 0;
        arg0->unk6 = 0;
        temp->unk28 = temp->unk4;
    }
    return 0;
}
